#include <LPC21xx.H>
#include"header.h"

int id1;

void i2c_init(void)
{
    PINSEL0|=0x50;       // Select I2C functionality on P0.2 and P0.3 pins
    I2CONSET=(1<<6);     // I2EN=1, AA=0, Master Mode
    I2SCLH=I2SCLL=75;    // Standard speed mode (100kbps)
}

#define SI ((I2CONSET>>3)&1)

void i2c_send(u8 sa,u8 mr,u8 data)
{
    /* Step 1: Generate START condition */
    I2CONSET=(1<<5);
    I2CONCLR=(1<<3);
    while(SI==0);
    I2CONCLR=(1<<5);

    /* Step 2: Send SA+W and check ACK */
    I2DAT=sa;
    I2CONCLR=(1<<3);
    while(SI==0);

    if(I2STAT==0x20)
    {
        uart0_tx_string("SendErr: SA+W\r\n");
        goto exit;
    }

    /* Step 3: Send memory register address and check ACK */
    I2DAT=mr;
    I2CONCLR=(1<<3);
    while(SI==0);

    if(I2STAT==0x30)
    {
        uart0_tx_string("sendErr: Mr Addr\r\n");
        goto exit;
    }

    /* Step 4: Send data and check ACK */
    I2DAT=data;
    I2CONCLR=(1<<3);
    while(SI==0);

    if(I2STAT==0x30)
    {
        uart0_tx_string("sendErr: Data\r\n");
    }

    /* Step 5: Generate STOP condition */
exit:
    I2CONSET=(1<<4);
    I2CONCLR=(1<<3);
}

u8 i2c_receive(u8 sa, u8 mr)
{
    u8 temp;

    /* Step 1: Generate START condition */
    I2CONSET=(1<<5);
    I2CONCLR=(1<<3);
    while(SI==0);
    I2CONCLR=(1<<5);

    /* Step 2: Send SA+W and check ACK */
    I2DAT=sa&0xFE;
    I2CONCLR=(1<<3);
    while(SI==0);
    uart0_tx_string("Status received \r\n");

    if(I2STAT==0x20)
    {
        uart0_tx_string("rec Err: SA+W\r\n");
        goto exit;
    }

    /* Step 3: Send memory register address and check ACK */
    I2DAT=mr;
    I2CONCLR=(1<<3);
    while(SI==0);

    if(I2STAT==0x30)
    {
        uart0_tx_string("rec Err: Mr Addr\r\n");
        goto exit;
    }

    /* Step 4: Generate repeated START condition */
    I2CONSET=(1<<5);
    I2CONCLR=(1<<3);
    while(SI==0);
    I2CONCLR=(1<<5);

    /* Step 5: Send SA+R and check ACK */
    I2DAT=sa;
    I2CONCLR=(1<<3);
    while(SI==0);

    if(I2STAT==0x48)
    {
        uart0_tx_string("rec Err: SA+R\r\n");
        goto exit;
    }

    /* Step 6: Read data and send NACK */
    I2CONCLR=(1<<3);
    while(SI==0);
    temp=I2DAT;

    /* Step 7: Generate STOP condition */
exit:
    I2CONSET=(1<<4);
    I2CONCLR=(1<<3);

    /* Step 8: Return data */
    return temp;
}

void i2c_read_buf(u8 sa,u8 mr,u8 *buf,u8 len)
{
    u8 i;

    /* START */
    I2CONSET=(1<<5);
    I2CONCLR=(1<<3);
    while(SI==0);
    I2CONCLR=(1<<5);

    /* Slave + Write */
    I2DAT=(sa&0XFE);
    I2CONCLR=(1<<3);
    while(SI==0);

    if(I2STAT==0x20)
    {
        uart0_tx_string("mult Err: SA+W\r\n");
        goto exit;
    }

    /* Register */
    I2DAT=mr;
    I2CONCLR=(1<<3);
    while(SI==0);

    if(I2STAT==0x30)
    {
        uart0_tx_string("mult Err: Mr Addr\r\n");
        goto exit;
    }

    /* Restart */
    I2CONSET=(1<<5);
    I2CONCLR=(1<<3);
    while(SI==0);
    I2CONCLR=(1<<5);

    /* Slave + Read */
    I2DAT=sa;
    I2CONCLR=(1<<3);
    while(SI==0);

    if(I2STAT==0x48)
    {
        uart0_tx_string("mult Err: SA+R\r\n");
        goto exit;
    }

    /* Read bytes */
    for(i=0;i<len;i++)
    {
        if(i==(len-1))
        {
            /* Last byte: send NACK */
            I2CONCLR=(1<<2);
        }
        else
        {
            /* More bytes: send ACK */
            I2CONSET=(1<<2);
        }

        I2CONCLR=(1<<3);
        while(SI==0);
        buf[i]=I2DAT;
    }

exit:
    I2CONSET=(1<<4);       /* STOP */
    I2CONCLR=(1<<3);
}
