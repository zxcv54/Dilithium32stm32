#include "rng.h"
#include <stdint.h>
#include <stddef.h>

/*
 * 说明：
 * 这是一个实验用的简化 PRNG，实现目标是：
 * 1. 保持与现有 Dilithium 测试代码兼容
 * 2. 不依赖 OpenSSL
 * 3. 能在 STM32 上直接运行
 *
 * 注意：
 * - 这不是生产级安全 RNG
 * - 适合功能验证、流程测试、侧信道实验触发
 */

static uint32_t rng_state[4] = {
    0x12345678u, 0x9ABCDEF0u, 0x0F1E2D3Cu, 0x4B5A6978u
};

/* 一个简单的 32-bit 混合函数，用于吸收 seed */
static uint32_t mix32(uint32_t x)
{
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}

/* xorshift128 类风格状态推进 */
static uint32_t prng_next_u32(void)
{
    uint32_t t = rng_state[3];
    uint32_t s = rng_state[0];

    rng_state[3] = rng_state[2];
    rng_state[2] = rng_state[1];
    rng_state[1] = s;

    t ^= t << 11;
    t ^= t >> 8;
    t ^= s ^ (s >> 19);

    rng_state[0] = t;
    return t;
}

void randombytes_init(unsigned char *entropy_input,
                      unsigned char *personalization_string,
                      int security_strength)
{
    uint32_t s0 = 0x243F6A88u;
    uint32_t s1 = 0x85A308D3u;
    uint32_t s2 = 0x13198A2Eu;
    uint32_t s3 = 0x03707344u;
    size_t i;

    (void)personalization_string;
    (void)security_strength;

    /* 吸收 48 字节输入 */
    if (entropy_input != NULL) {
        for (i = 0; i < 48; i++) {
            uint32_t v = (uint32_t)entropy_input[i];
            s0 = mix32(s0 ^ (v + (uint32_t)i));
            s1 = mix32(s1 ^ (v << ((i & 3u) * 8u)));
            s2 = mix32(s2 + v + (uint32_t)(i * 17u));
            s3 = mix32(s3 ^ (v + (uint32_t)(i * 33u)));
        }
    }

    rng_state[0] = s0;
    rng_state[1] = s1;
    rng_state[2] = s2;
    rng_state[3] = s3;

    /* 预热若干轮，避免初始相关性 */
    for (i = 0; i < 16; i++) {
        (void)prng_next_u32();
    }
}

int randombytes(unsigned char *x, unsigned long long xlen)
{
    unsigned long long i = 0;
    uint32_t r = 0;
    unsigned int used = 4;

    if (x == NULL) {
        return -1;
    }

    while (i < xlen) {
        if (used >= 4) {
            r = prng_next_u32();
            used = 0;
        }

        x[i] = (unsigned char)((r >> (8u * used)) & 0xFFu);
        used++;
        i++;
    }

    return 0;
}