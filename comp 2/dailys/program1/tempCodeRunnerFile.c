Status bit_flags_unset_flag(BIT_FLAGS hBit_flags,int flag_position)
{
   Bit_flags* pBit_flags = (Bit_flags*)hBit_flags;

    if (flag_position >= pBit_flags->capacity)
    {
        return FAILURE;
    }
       int int_index = flag_position / 32;
       int diff = flag_position % 32;

       pBit_flags->data[int_index] &= ~(1<< diff);

    return SUCCESS;
}
