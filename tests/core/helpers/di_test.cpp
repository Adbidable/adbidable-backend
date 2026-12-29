#include <memory>
#include <utility>

#include <gtest/gtest.h>

#include "core/helpers/di.hpp"

namespace adbidable::core::helpers::di {
namespace {

struct Source {
  virtual ~Source() = default;
  virtual int value() const = 0;
};

struct FixedSource final : Source {
  int value() const override {
    return 42;
  }
};

struct Consumer {
  explicit Consumer(std::unique_ptr<Source> source)
      : source(std::move(source)) {}

  int handle(int increment) {
    offset += increment;
    return source->value() + offset;
  }

  std::unique_ptr<Source> source;
  int offset = 0;
};

TEST(DiTest, ConstructsConcreteTypesWithoutBindings) {
  const auto injector = make_injector();
  EXPECT_EQ(injector.create<FixedSource>().value(), 42);
}

TEST(DiTest, InjectsTheBoundImplementationIntoAConstructor) {
  const auto injector = make_injector(bind<Source, FixedSource>());
  const auto consumer = injector.create<Consumer>();
  ASSERT_NE(consumer.source, nullptr);
  EXPECT_EQ(consumer.source->value(), 42);
}

TEST(DiTest, CallbackCopiesShareOneHandlerAfterInjectorDestruction) {
  const auto callback =
    make_callback<Consumer>(make_injector(bind<Source, FixedSource>()));
  const auto copy = callback;
  EXPECT_EQ(callback(1), 43);
  EXPECT_EQ(copy(2), 45);
}

TEST(DiTest, SeparateRegistrationsHaveIndependentHandlers) {
  const auto injector = make_injector(bind<Source, FixedSource>());
  const auto first = make_callback<Consumer>(injector);
  const auto second = make_callback<Consumer>(injector);
  EXPECT_EQ(first(1), 43);
  EXPECT_EQ(second(1), 43);
}

} // namespace
} // namespace adbidable::core::helpers::di
