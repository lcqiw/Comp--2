#include <stdio.h>
#include <stdlib.h>
#include "bit_flags.h"
#include "status.h"

int main(int argc, char* argv[])
{
  BIT_FLAGS* flags = bit_flags_init_number_of_bits(32);
    if (flags == NULL) {
        printf("Failed to initialize bit flags.\n");
        return 1;
    }

    bit_flags_set_flag(flags, 5);
    printf("Flag at position 5: %d\n", bit_flags_check_flag(flags, 5));
    bit_flags_destroy(&flags);

    return 0;
}
