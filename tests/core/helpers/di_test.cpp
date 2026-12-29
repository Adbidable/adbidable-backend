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

  std::unique_ptr<Source> source;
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

} // namespace
} // namespace adbidable::core::helpers::di
