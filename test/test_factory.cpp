#include <gtest/gtest.h>
#include "Factory.h"

TEST(Factory, CreatesAllTypes)
{
    NPCFactory factory;
    auto k = factory.create("Странствующий рыцарь", "Art", 1, 1);
    auto e = factory.create("Эльф", "Legolas", 2, 2);
    auto d = factory.create("Друид", "Merlin", 3, 3);

    ASSERT_NE(k, nullptr);
    ASSERT_NE(e, nullptr);
    ASSERT_NE(d, nullptr);

    EXPECT_EQ(k->getType(), "Странствующий рыцарь");
    EXPECT_EQ(e->getType(), "Эльф");
    EXPECT_EQ(d->getType(), "Друид");
}