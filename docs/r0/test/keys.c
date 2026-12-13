void sampleKeys(void)
{
    volatile unsigned short *input = (volatile unsigned short *)0x04000130;
    volatile unsigned short *output = (volatile unsigned short *)0x02000000;
    for (;;)
        *output = *input;
}
