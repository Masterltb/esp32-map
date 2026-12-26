#include <unity.h>

#include "backoff.h"
#include "jpeg_check.h"
#include "long_press.h"
#include "map_url.h"

void setUp() {}
void tearDown() {}

void test_backoff_grows_and_caps() {
    core::Backoff b(5000, 60000);
    TEST_ASSERT_EQUAL_UINT32(0, b.nextDelayMs());
    b.onFailure();
    TEST_ASSERT_EQUAL_UINT32(5000, b.nextDelayMs());
    b.onFailure();
    TEST_ASSERT_EQUAL_UINT32(10000, b.nextDelayMs());
    for (int i = 0; i < 40; ++i) b.onFailure();
    TEST_ASSERT_EQUAL_UINT32(60000, b.nextDelayMs());
}

void test_backoff_resets_on_success() {
    core::Backoff b(1000, 8000);
    b.onFailure();
    b.onFailure();
    b.onSuccess();
    TEST_ASSERT_EQUAL_UINT32(0, b.nextDelayMs());
    TEST_ASSERT_EQUAL_UINT32(0, b.failures());
}

void test_map_url_builds_and_trims_slash() {
    char out[96];
    TEST_ASSERT_TRUE(core::buildMapUrl(out, sizeof out, "https://app.vercel.app/", "d1"));
    TEST_ASSERT_EQUAL_STRING("https://app.vercel.app/api/device/d1/map.jpg", out);
}

void test_map_url_rejects_bad_input() {
    char out[96];
    TEST_ASSERT_FALSE(core::buildMapUrl(out, sizeof out, "ftp://x", "d1"));
    TEST_ASSERT_FALSE(core::buildMapUrl(out, sizeof out, "https://x", ""));
    TEST_ASSERT_EQUAL_CHAR('\0', out[0]);
}

void test_map_url_detects_truncation() {
    char tiny[16];
    TEST_ASSERT_FALSE(core::buildMapUrl(tiny, sizeof tiny, "https://app.vercel.app", "device-1"));
    TEST_ASSERT_EQUAL_CHAR('\0', tiny[0]);
}

void test_jpeg_check() {
    const uint8_t ok[] = {0xFF, 0xD8, 0x00, 0x01, 0xFF, 0xD9};
    const uint8_t html[] = {'<', 'h', 't', 'm', 'l', '>'};
    const uint8_t cut[] = {0xFF, 0xD8, 0x00, 0x01, 0x02, 0x03};
    TEST_ASSERT_TRUE(core::looksLikeJpeg(ok, sizeof ok));
    TEST_ASSERT_FALSE(core::looksLikeJpeg(html, sizeof html));
    TEST_ASSERT_FALSE(core::looksLikeJpeg(cut, sizeof cut));
    TEST_ASSERT_FALSE(core::looksLikeJpeg(ok, 2));
}

void test_long_press_fires_after_hold() {
    core::LongPress p(300, 100);
    TEST_ASSERT_FALSE(p.update(true, 1000));
    TEST_ASSERT_FALSE(p.update(true, 1100));
    TEST_ASSERT_FALSE(p.update(true, 1200));
    TEST_ASSERT_TRUE(p.update(true, 1300));
}

void test_long_press_restarts_on_release_or_gap() {
    core::LongPress p(200, 100);
    p.update(true, 0);
    p.update(false, 100);
    TEST_ASSERT_FALSE(p.update(true, 200));
    TEST_ASSERT_FALSE(p.update(true, 10000));  // unobserved stretch does not count
    TEST_ASSERT_FALSE(p.update(true, 10100));
    TEST_ASSERT_TRUE(p.update(true, 10200));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_backoff_grows_and_caps);
    RUN_TEST(test_backoff_resets_on_success);
    RUN_TEST(test_map_url_builds_and_trims_slash);
    RUN_TEST(test_map_url_rejects_bad_input);
    RUN_TEST(test_map_url_detects_truncation);
    RUN_TEST(test_jpeg_check);
    RUN_TEST(test_long_press_fires_after_hold);
    RUN_TEST(test_long_press_restarts_on_release_or_gap);
    return UNITY_END();
}
