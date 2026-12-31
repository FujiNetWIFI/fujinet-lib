/**
 * @file image.c
 * @brief Image parser tests: converting a fetched JPEG to screen data.
 */

#include "broken.h"

#include "image.h"
#include "harness.h"
#include "constants.h"
#include <fujinet-network.h>

#ifndef _CMOC_VERSION_
#include <stdio.h>
#include <string.h>
#endif /* _CMOC_VERSION_ */

/* 8 header bytes, then 8 rows of 16 one-bit pixels */
#define IMAGE_OUTPUT "size=16,8;header"
#define IMAGE_LEN    (8 + 8 * 2)
/* Room for more than there is, so a read has to stop at the end */
#define REPLY_LEN    48

/* The firmware's UNSUPPORTED_MEDIA */
#define IMAGE_ERROR_UNSUPPORTED 216

void test_image_parse(void)
{
  uint8_t err;
  int16_t count;
  uint8_t reply[REPLY_LEN];

  SECTION("image parse and read");

#ifdef FN_BROKEN_network_image_parse
  SKIP(network_image_parse);
#else
  err = network_open(NET_IMAGE_URL, OPEN_MODE_HTTP_GET, OPEN_TRANS_NONE);
  TEST("open JPEG", err == FN_ERR_OK);

  err = network_image_parse(NET_IMAGE_URL, IMAGE_OUTPUT);
  TEST("image parse succeeds", err == FN_ERR_OK);

  memset(reply, 0, sizeof(reply));
  count = network_read(NET_IMAGE_URL, reply, sizeof(reply));
  printf("  count=%d net_error=%u\n", (int) count, (unsigned) fn_network_error);
  TEST("read returns the whole converted image", count == IMAGE_LEN);
  TEST("read ended at end of file", fn_network_error == NETWORK_ERROR_END_OF_FILE);
  TEST("header has the size asked for",
       reply[0] == 16 && !reply[1] && reply[2] == 8 && !reply[3]);

  err = network_close(NET_IMAGE_URL);
  TEST("close JPEG", err == FN_ERR_OK);
#endif /* FN_BROKEN_network_image_parse */

  END_OF_TEST();
}

void test_image_bad_output(void)
{
  uint8_t err;

  SECTION("image parse with a bad output string");

#if defined(FN_BROKEN_network_image_parse) || defined(FN_BROKEN_transaction_error)
  SKIP(network_image_parse);
#else
  err = network_open(NET_IMAGE_URL, OPEN_MODE_HTTP_GET, OPEN_TRANS_NONE);
  TEST("open JPEG", err == FN_ERR_OK);

  err = network_image_parse(NET_IMAGE_URL, "format=no-such-format");
  TEST("unknown format reports an error", err != FN_ERR_OK);

  err = network_close(NET_IMAGE_URL);
  TEST("close JPEG", err == FN_ERR_OK);
#endif /* FN_BROKEN_network_image_parse */

  END_OF_TEST();
}

void test_image_not_an_image(void)
{
  uint8_t err;
  int16_t count;
  uint8_t reply[REPLY_LEN];

  SECTION("image parse of an HTML page");

#ifdef FN_BROKEN_network_image_parse
  SKIP(network_image_parse);
#else
  err = network_open(NET_HTML_URL, OPEN_MODE_HTTP_GET, OPEN_TRANS_NONE);
  TEST("open HTML page", err == FN_ERR_OK);

  err = network_image_parse(NET_HTML_URL, IMAGE_OUTPUT);
  TEST("image parse accepts the output string", err == FN_ERR_OK);

  count = network_read(NET_HTML_URL, reply, sizeof(reply));
  printf("  count=%d net_error=%u\n", (int) count, (unsigned) fn_network_error);
  TEST("read returns nothing", count == 0);
  TEST("the error says it is not an image",
       fn_network_error == IMAGE_ERROR_UNSUPPORTED);

  err = network_close(NET_HTML_URL);
  TEST("close HTML page", err == FN_ERR_OK);
#endif /* FN_BROKEN_network_image_parse */

  END_OF_TEST();
}
