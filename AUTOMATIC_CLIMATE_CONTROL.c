#pragma config FOSC = EXTRC_CLKOUT
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config MCLRE = ON
#pragma config CP = OFF
#pragma config CPD = OFF
#pragma config BOREN = OFF
#pragma config IESO = ON
#pragma config FCMEN = ON
#pragma config LVP = OFF

#pragma config BOR4V = BOR40V
#pragma config WRT = OFF

#include <xc.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define TRIG RC0
#define ECHO RC1
#define _XTAL_FREQ 4000000
int read=0,distance=0;
int sample=0,voltage=0,cel=0,fah=0;
int t1, t2, t3, t4;
int button_1=0,button_2=0,button_3=0;
int TEM;
void enable()
{
    RE1=1;
    __delay_ms(100);
    RE1=0;
    __delay_ms(100);
}
void lcd(char c,char data)
{
    RE0=c;
    PORTD=data;
    enable();
}
void write_eeprom(char ad, char d)
{

    EEADR=ad;
    EEDAT=d;
    EEPGD=0;
    WREN=1;
    EECON2=0X55;
    EECON2=0XAA;
    WR=1;
    while(EEIF==0);
    EEIF=0;
}
char read_eeprom(char ad)
{
    EEADR=ad;
    EEPGD=0;
    RD=1;
    char data=EEDAT;
    return data;
}

void __interrupt()ADC()
{
	if(ADIF==1)
	{
		sample=ADRESL+(ADRESH*256);
	}
	ADIF=0;
}

void str(char data[])
{
    lcd(0,0x01);
    lcd(0,0x80);
    for (int i=0;data[i]!='\0';i++)
    {
        lcd(1,data[i]);
    }
}
void AUTO_MODE()
{

        if(cel>TEM)
        {
            RC3=1;
            str("AT_AC_ON");
        }
        if(cel<TEM)
        {
            RC3=0;
            str("AT_AC_OFF");
        }

}
void SET_TEM()
{
    int a=1;
    str("SET_MODE");
    while(a)
    {
        if(RA1)
        {
            while(RA1);
            TEM++;
        }
        if(RA2)
        {
            while(RA2);
            TEM--;
        }
        if(RA3)
        {
            write_eeprom(4,(t3));
            write_eeprom(5,(t4));
            a=0;
        }

    t3 = (TEM / 10)+48;
    t4 = (TEM % 10)+48;

    lcd(0,0X8B);
    lcd(1,t3);
    lcd(1,t4);
    lcd(1,223);
    lcd(1,'C');
    }
}
void sonic()
{
        TMR1=0;
        TRIG=1;
        __delay_us(10);
        TRIG=0;
        __delay_us(10);
        while(ECHO==0);
        T1CON=1;
        while(ECHO==1);
        T1CON=0;
        read=TMR1;
        distance =read/58;
        if(distance<50)
        {
             RC2=1;
             //str("DANGER");
        }
        else
        {
            RC2=0;
        }
}
void LM35()
{
    	GO=1;

        t3 = (TEM / 10)+48;
        t4 = (TEM % 10)+48;
        lcd(0,0X8B);
        lcd(1,(t3));
        lcd(1,(t4));
        lcd(1,223);
        lcd(1,'C');

        lcd(0,0xC0);
		lcd(1,(sample/1000)+48);
		lcd(1,((sample%1000)/100)+48);
		lcd(1,(((sample%1000)%100)/10)+48);
		lcd(1,((((sample%1000)%100)%10)+48));

		cel=(int)(sample*0.490196078433);
		lcd(0,0xCB);
		lcd(1,(cel/100)+48);
		lcd(1,(((cel%100)/10)+48));
		lcd(1,(((cel%100)%10)+48));
		lcd(1,223);
		lcd(1,'C');
}
void memory()
{
    t3 = read_eeprom(4);
    t4 = read_eeprom(5);
    //t3 = t1 - 48;
    //t4 = t2 - 48;
    TEM = ((t3-48) * 10) + (t4-48);
}
void main()
{
    PORTA=PORTC=0X00;
    TRISC=0X02;
    PORTD=0X00;
    TRISA=0x0F;
    TRISD=0X00;
    PORTE=0X00;
    TRISE=0X00;
    ANSEL=0X01;
	ADCON0=0X81;
	ADCON1=0X80;
	INTCON=0XC0;
	ADIE=1;
    lcd(0,0x01);
    lcd(0,0x38);
    lcd(0,0x0e);
    for(int i=0;i<125;i++)
    {
    write_eeprom(i,'0');
    }
    memory();

    while(1)
    {
        sonic();              //REVERSE PARKING SENSOR
        LM35();               //CAR AC TEMPERATURE
        if(RA1==1)
        {
            while(RA1==1);
            button_1++;
            lcd(0,0xc6);
            lcd(1,button_1+48);
            if(button_1==1)
            {
            RC3=1;
            str("AC_ON");
            }
            if(button_1==2)
            {
             RC3=0;
             str("AC_OFF");
             button_1=0;
            }
        }
        if(RA2==1)
        {
             while(RA1==1);
             button_2++;

            if(button_2==1)                 //AUTO_MODE
            {
             AUTO_MODE();
            }
            if(button_2==2)
            {
                str("NORMAL_MODE");
                RC3=0;
                button_2=0;
            }

        }
        if(RA3==1)
        {
             while(RA3==1);
             button_3++;

            if(button_3==1)                //SET AUTO_MODE TIME
            {
              SET_TEM();
            }
            if(button_3==2)
            {
                str("END");
                button_3=0;
            }


        }

    }
}
