void lcd_data(unsigned int data)
{
IOCLR1=0XFE0000;
IOSET1=(data&0XF0)<<16;
IOSET1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;

IOCLR1=0XFE0000;
IOSET1=(data&0X0F)<<20;
IOSET1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;
}
void lcd_cmd(unsigned int cmd)
{
IOCLR1=0XFE0000;
IOSET1=(cmd&0XF0)<<16;
IOCLR1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;

IOCLR1=0XFE0000;
IOSET1=(data&0X0F)<<20;
IOCLR1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;
}
void lcd_init(void)
{
IODIR1=0XFE0000;
lcd_cmd(0x02);
lcd_cmd(0x0e);
lcd_cmd(0x28);
}