#define QOL_IMPLEMENTATION
#define QOL_STRIP_PREFIX
#include "../libs/build.h"

QOL_TEST(test_foo) {
    int ret = 0; 
    QOL_TEST_TRUTHY(0 == ret, "Test Foo Bar");
}

