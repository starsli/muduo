// Boost.Test 宏桩，仅供 clangd 解析单元测试文件使用。
// 把测试用例变成普通函数；断言保留表达式，以便其中的符号仍能跳转。
#ifndef CLANGD_STUB_BOOST_TEST_UNIT_TEST_HPP
#define CLANGD_STUB_BOOST_TEST_UNIT_TEST_HPP

#define BOOST_AUTO_TEST_CASE(name) static void name()
#define BOOST_AUTO_TEST_SUITE(name) namespace boost_test_suite_##name
#define BOOST_AUTO_TEST_SUITE_END() // namespace

#define BOOST_CHECK(expr) do { (void)(expr); } while (0)
#define BOOST_REQUIRE(expr) do { (void)(expr); } while (0)
#define BOOST_CHECK_EQUAL(a, b) do { (void)((a) == (b)); } while (0)
#define BOOST_REQUIRE_EQUAL(a, b) do { (void)((a) == (b)); } while (0)
#define BOOST_CHECK_NE(a, b) do { (void)((a) != (b)); } while (0)
#define BOOST_CHECK_CLOSE(a, b, eps) do { (void)(a); (void)(b); } while (0)
#define BOOST_CHECK_THROW(expr, ex) do { (void)sizeof(ex); } while (0)
#define BOOST_TEST_MESSAGE(msg) do { } while (0)

#endif  // CLANGD_STUB_BOOST_TEST_UNIT_TEST_HPP
