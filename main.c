#include "stm32f4xx_hal.h"
#include "test_sign.h"

volatile int g_ret;
volatile test_result_t g_result;

void SystemClock_Config(void);

int main(void)
{
    HAL_Init();
    SystemClock_Config();

    g_ret = run_random_keygen_sign_5000((test_result_t *)&g_result);

    while (1) {
    }
}