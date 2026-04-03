#include <stdio.h>
#include "test_sign.h"

int main(void)
{
    int ret;
    test_result_t result;

    ret = run_random_keygen_sign_5000(&result);

    printf("run_random_keygen_sign_5000 return: %d\n", ret);
    printf("keygen_success = %u\n", result.keygen_success);
    printf("keygen_fail    = %u\n", result.keygen_fail);
    printf("sign_success   = %u\n", result.sign_success);
    printf("sign_fail      = %u\n", result.sign_fail);
  
    return 0;
}