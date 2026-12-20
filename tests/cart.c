/* Round-trip checks for tic_cart_save / tic_cart_load:
 * - CHUNK_LANG must advance the output buffer pointer so cart->lang survives save/load.
 * - Full-capacity code (TIC_CODE_SIZE) and binary (TIC_BINARY_SIZE) must use bank
 *   indices (size - 1) / TIC_BANK_SIZE down to 0 instead of overflowing into an extra
 *   bank index.
 *
 * Target cart-test in cmake/tests.cmake; ctest -R cart-test runs it.
 */
#include "cart.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void test_lang_roundtrip(void)
{
    tic_cartridge* src = calloc(1, sizeof *src);
    tic_cartridge* dst = calloc(1, sizeof *dst);
    u8* buffer = malloc(TIC_CART_SAVE_SIZE);
    assert(src && dst && buffer);

    src->lang = 17;
    memcpy(src->code.data, "print('hi')", 11);

    s32 size = tic_cart_save(src, buffer);
    assert(size > 0);

    tic_cart_load(dst, buffer, size);
    assert(dst->lang == 17);
    assert(strcmp(dst->code.data, "print('hi')") == 0);

    free(buffer);
    free(dst);
    free(src);
    puts("lang roundtrip ok");
}

static void test_full_binary_roundtrip(void)
{
    tic_cartridge* src = calloc(1, sizeof *src);
    tic_cartridge* dst = calloc(1, sizeof *dst);
    u8* buffer = malloc(TIC_CART_SAVE_SIZE);
    assert(src && dst && buffer);

    src->binary.size = TIC_BINARY_SIZE;
    for(u32 i = 0; i < TIC_BINARY_SIZE; i++)
        src->binary.data[i] = (char)((i / TIC_BANK_SIZE) + 1);

    s32 size = tic_cart_save(src, buffer);
    assert(size > 0);

    tic_cart_load(dst, buffer, size);
    assert(dst->binary.size == TIC_BINARY_SIZE);
    assert(memcmp(dst->binary.data, src->binary.data, TIC_BINARY_SIZE) == 0);

    free(buffer);
    free(dst);
    free(src);
    puts("full binary roundtrip ok");
}

static void test_full_code_roundtrip(void)
{
    tic_cartridge* src = calloc(1, sizeof *src);
    tic_cartridge* dst = calloc(1, sizeof *dst);
    u8* buffer = malloc(TIC_CART_SAVE_SIZE);
    assert(src && dst && buffer);

    for(u32 i = 0; i < TIC_CODE_SIZE; i++)
        src->code.data[i] = (char)('A' + (i / TIC_BANK_SIZE));

    s32 size = tic_cart_save(src, buffer);
    assert(size > 0);

    tic_cart_load(dst, buffer, size);
    assert(memcmp(dst->code.data, src->code.data, TIC_CODE_SIZE) == 0);

    free(buffer);
    free(dst);
    free(src);
    puts("full code roundtrip ok");
}

int main(void)
{
    test_lang_roundtrip();
    test_full_binary_roundtrip();
    test_full_code_roundtrip();

    puts("cart checks passed");
    return 0;
}
