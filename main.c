// PIC18F4580 OLED MUSIC WAVE ANIMATION
// SSD1306 / SH1106 OLED
// XC8 Compiler

#include <xc.h>

#define _XTAL_FREQ 20000000
#define OLED_ADDR 0x78

//================================================
// CONFIG BITS
//================================================

#pragma config OSC = HS
#pragma config WDT = OFF
#pragma config LVP = OFF
#pragma config PBADEN = OFF
#pragma config MCLRE = ON

//================================================
// OLED BUFFER
//================================================

unsigned char buffer[1024];

//================================================
// I2C FUNCTIONS
//================================================

void I2C_Wait()
{
    while((SSPCON2 & 0x1F) || (SSPSTAT & 0x04));
}

void I2C_Start()
{
    I2C_Wait();
    SEN = 1;
}

void I2C_Stop()
{
    I2C_Wait();
    PEN = 1;
}

void I2C_Write(unsigned char data)
{
    I2C_Wait();

    SSPBUF = data;

    while(!PIR1bits.SSPIF);

    PIR1bits.SSPIF = 0;
}

void I2C_Init()
{
    TRISC3 = 1;
    TRISC4 = 1;

    SSPSTAT = 0x80;
    SSPCON1 = 0x28;

    SSPADD = 49;

    __delay_ms(10);
}

//================================================
// OLED FUNCTIONS
//================================================

void OLED_Command(unsigned char cmd)
{
    I2C_Start();

    I2C_Write(OLED_ADDR);

    I2C_Write(0x00);

    I2C_Write(cmd);

    I2C_Stop();
}

void OLED_Init()
{
    __delay_ms(100);

    OLED_Command(0xAE);

    OLED_Command(0xD5);
    OLED_Command(0x80);

    OLED_Command(0xA8);
    OLED_Command(0x3F);

    OLED_Command(0xD3);
    OLED_Command(0x00);

    OLED_Command(0x40);

    OLED_Command(0xA1);

    OLED_Command(0xC8);

    OLED_Command(0xDA);
    OLED_Command(0x12);

    OLED_Command(0x81);
    OLED_Command(0xCF);

    OLED_Command(0xA4);

    OLED_Command(0xA6);

    OLED_Command(0xAF);
}

void OLED_SetCursor(unsigned char page, unsigned char col)
{
    OLED_Command(0xB0 + page);

    OLED_Command(0x00 + (col & 0x0F));

    OLED_Command(0x10 + ((col >> 4) & 0x0F));
}

//================================================
// OLED UPDATE
//================================================

void OLED_Update()
{
    unsigned char page;
    unsigned int i;

    for(page=0; page<8; page++)
    {
        OLED_SetCursor(page,0);

        I2C_Start();

        I2C_Write(OLED_ADDR);

        I2C_Write(0x40);

        for(i=0;i<128;i++)
        {
            I2C_Write(buffer[page*128+i]);
        }

        I2C_Stop();
    }
}

//================================================
// CLEAR BUFFER
//================================================

void OLED_Clear()
{
    unsigned int i;

    for(i=0;i<1024;i++)
    {
        buffer[i]=0x00;
    }
}

//================================================
// DRAW PIXEL
//================================================

void OLED_DrawPixel(unsigned char x,unsigned char y)
{
    unsigned int index;

    index = x + (y/8)*128;

    buffer[index] |= (1 << (y%8));
}

//================================================
// DRAW VERTICAL BAR
//================================================

void OLED_DrawBar(unsigned char x,
                  unsigned char height)
{
    unsigned char y;

    for(y=63; y>(63-height); y--)
    {
        OLED_DrawPixel(x,y);
        OLED_DrawPixel(x+1,y);
        OLED_DrawPixel(x+2,y);
    }
}

//================================================
// MUSIC WAVE ANIMATION
//================================================

const unsigned char wave1[16] =
{
10,20,35,50,
25,15,45,60,
30,10,40,55,
20,35,15,45
};

const unsigned char wave2[16] =
{
45,15,25,60,
35,50,10,30,
55,20,40,15,
50,25,35,10
};

//================================================
// MAIN
//================================================

void main()
{
    unsigned char i;

    ADCON1 = 0x0F;

    I2C_Init();

    OLED_Init();

    while(1)
    {
        // FRAME 1
        OLED_Clear();

        for(i=0;i<16;i++)
        {
            OLED_DrawBar(8 + (i*7), wave1[i]);
        }

        OLED_Update();

        __delay_ms(250);

        // FRAME 2
        OLED_Clear();

        for(i=0;i<16;i++)
        {
            OLED_DrawBar(8 + (i*7), wave2[i]);
        }

        OLED_Update();

        __delay_ms(250);
    }
}