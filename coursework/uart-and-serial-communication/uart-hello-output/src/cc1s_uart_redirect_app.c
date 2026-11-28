#include <stdio.h>
#include "mp_supported_mcu.h"
#include "mp_uart_redirect.h"

void mp_app(void) {
    printf("Hello World!\n");

    SET_STDIN_TO_NO_BUFFER;
    char str[50];
    while (1) {
        printf("Input a string: \n");
        scanf("%s", str);
        printf("The string you have just input is %s.\n", str);
    }
}
