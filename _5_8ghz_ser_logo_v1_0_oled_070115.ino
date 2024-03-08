/*
  20.07.2013
  SerPanRC@yandex.ru
  http://forum.rcdesign.ru/f90/thread327590.html
  
  */

#include <SPI.h>
#include <Wire.h>
#include <EEPROM.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_DC 8
#define OLED_CS 9
#define OLED_CLK 5
#define OLED_MOSI 6
#define OLED_RESET 7
Adafruit_SSD1306 display(OLED_MOSI, OLED_CLK, OLED_DC, OLED_RESET, OLED_CS);
//***Добавляю питание от ног ардуины для упрощения подключения  
#define VCColed 4
#define GNDoled 3

#define SSP 10 //вывод приемника

//Подключение кнопок
#define Bolche A0
#define Regim A2
#define Menche A3
#define Vvod A1

#define Voltage A7
#define Rssiin A5 // вход RSSI

#define Buzzer 2

byte column=0; // cтолбец
int VoltConst = 431;
unsigned int n=0;
byte data0=0; 
byte data1=0;
byte data2=0;
byte data3=0;
byte RCV_start_flag=0;
byte SPC_start_flag=0;
byte VLT_start_flag=0;
byte LowBat_flag=0;
unsigned int Freguency=0;
unsigned int VoltDivider;
unsigned int Delitel;
byte DelitelH ;
byte DelitelL ;
byte var =0; // режим, 0- прием, 1- спектр, 2- скан
int sval=0;  //Значение RSSI
int RSSI = 0;// максимум АРУ
int spec =0; //высота столбца RSSI
int MAXi = 0;// i при макс АРУ
float vval=0;//измерение батареи
float volt=0;//значение в вольтах
byte nS=0;//кол-во банок АКБ
unsigned long old_millis=0;

//Логотип 5.8
static const unsigned char PROGMEM Logo [] = {
0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x1F, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0xF8, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8,
0x3F, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x80, 0xFC, 0x3E, 0x03, 0xE0, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xC0, 0x7C, 0x3E, 0x03, 0xE0, 0x7F, 0xFF, 0x00, 0x00, 0x1F,
0xF8, 0x07, 0xC0, 0x7C, 0x3E, 0x07, 0xE0, 0x7F, 0xFF, 0x00, 0x00, 0xFF, 0xFF, 0x07, 0xE0, 0x7C,
0x7C, 0x07, 0xC0, 0xFF, 0xFF, 0x00, 0x01, 0xFF, 0xFF, 0x83, 0xE0, 0x3E, 0x7C, 0x07, 0xC0, 0xFF,
0xFF, 0x00, 0x03, 0xFF, 0xFF, 0xC3, 0xE0, 0x3E, 0x7C, 0x0F, 0xC0, 0xFF, 0x80, 0x00, 0x03, 0xFE,
0x7F, 0xC3, 0xF0, 0x3E, 0x7C, 0x0F, 0x80, 0xFF, 0x00, 0x00, 0x03, 0xFE, 0x7F, 0xC1, 0xF0, 0x3E,
0xF8, 0x0F, 0x81, 0xFF, 0xE0, 0x00, 0x03, 0xFE, 0x7F, 0xC1, 0xF0, 0x1F, 0xF8, 0x1F, 0x81, 0xFF,
0xF8, 0x00, 0x03, 0xFF, 0xFF, 0xC1, 0xF8, 0x1F, 0xF8, 0x1F, 0x01, 0xFF, 0xFC, 0x00, 0x01, 0xFF,
0xFF, 0x80, 0xF8, 0x1F, 0xF8, 0x1F, 0x01, 0xFF, 0xFC, 0x00, 0x00, 0x7F, 0xFE, 0x00, 0xF8, 0x1F,
0xF8, 0x1F, 0x03, 0xFF, 0xFE, 0x00, 0x00, 0x7F, 0xFE, 0x00, 0xF8, 0x1F, 0xF8, 0x1F, 0x02, 0x07,
0xFE, 0x07, 0xC1, 0xFF, 0xFF, 0x80, 0xF8, 0x1F, 0xF8, 0x1F, 0x00, 0x03, 0xFE, 0x0F, 0xE1, 0xFF,
0xFF, 0x80, 0xF8, 0x1F, 0xF8, 0x1F, 0x80, 0x03, 0xFE, 0x1F, 0xF3, 0xFE, 0x7F, 0xC1, 0xF8, 0x1F,
0xFC, 0x0F, 0x80, 0x03, 0xFE, 0x1F, 0xF3, 0xFE, 0x7F, 0xC1, 0xF0, 0x3F, 0x7C, 0x0F, 0x82, 0x07,
0xFC, 0x1F, 0xF3, 0xFE, 0x7F, 0xC1, 0xF0, 0x3E, 0x7C, 0x0F, 0xC3, 0xFF, 0xFC, 0x1F, 0xF3, 0xFF,
0xFF, 0xC3, 0xF0, 0x3E, 0x7C, 0x07, 0xC1, 0xFF, 0xF8, 0x1F, 0xF1, 0xFF, 0xFF, 0x83, 0xE0, 0x3E,
0x7E, 0x07, 0xE0, 0xFF, 0xF0, 0x0F, 0xE0, 0xFF, 0xFF, 0x07, 0xE0, 0x7E, 0x3E, 0x03, 0xE0, 0x1F,
0xC0, 0x07, 0xC0, 0x1F, 0xF8, 0x07, 0xC0, 0x7C, 0x3E, 0x03, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x07, 0xC0, 0x7C, 0x3E, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x80, 0x7C,
0x1F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x1F, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0xF8, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70
};

void setup()
{
///////////////////////////////////////////////////////////////////
//***добавилась инициализация ног питания дисплея
  pinMode(VCColed, OUTPUT);
  pinMode(GNDoled, OUTPUT);
  digitalWrite(VCColed, HIGH);
  digitalWrite(GNDoled, LOW);
  
  pinMode (SSP, OUTPUT);
  pinMode (Buzzer, OUTPUT);
  
///////////////////////////////////////////////////////////////////
//***добавилась инициализация дисплея
  display.begin(SSD1306_SWITCHCAPVCC);
  // init done
  display.display(); // show splashscreen
  pinMode(Bolche, INPUT);
  digitalWrite(Bolche, HIGH);
  pinMode(Menche, INPUT);
  digitalWrite(Menche, HIGH);
  pinMode(Vvod, INPUT);
  digitalWrite(Vvod, HIGH);
  pinMode(Regim, INPUT);
  digitalWrite(Regim, HIGH);

  DelitelL= EEPROM.read(0);
  DelitelH= EEPROM.read(1);
  VoltDivider=EEPROM.read(5);

  Freguency= (DelitelH *32 + DelitelL)*2 +479;
  if (Freguency>6000 || Freguency<5500) Freguency=5645;
 
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

///////////////////////////////////////////////////////////////////
//***добавилось. Индикация логотипа
  for ( byte i = 3; i > 0; i--)
  {
    display.setCursor(40,i*8-8);
    display.println("SerPanRC");
    if (i < 3)
    {
      display.setCursor(19,i*8-8+10);
      display.println("modified Vilniz");
    }
    if (i < 2)
    {
      display.setCursor(37,i*8-8+20);
      display.println("& serenya");
    }
    if (i == 1)
    {
      display.drawBitmap(16, 32, Logo, 96, 32, 1);
      display.display();
      delay (1000);
    }
    display.display();
    delay (1000);
    display.clearDisplay();
    display.display();
  }

  // initialize SPI:
    SPI.begin();
    SPI.setBitOrder(LSBFIRST);
  
    digitalWrite(SSP,LOW);
    SPI.transfer(0x10);
    SPI.transfer(0x01);
    SPI.transfer(0x00);
    SPI.transfer(0x00);
    digitalWrite(SSP,HIGH);

    prog_freg();
}

void loop()
{
///////////////////////////////////////////////////////////////////
//***Индикация режима работы
  display.setCursor(80,0);
  clearText(3);
  if (var==0)
  {
    display.println("RCV");
    SPC_start_flag = 0;
  }
  if (var==1)
  {
    display.println("SPC");
    RCV_start_flag = 0;
  }
  if (var==2)
  {
    display.println("SCN");
    SPC_start_flag = 0;
    RCV_start_flag = 0;
  }
  if (var==3)  display.println("VLT");
  display.display();
    
  BatMeasure();

  while (digitalRead(Regim)==LOW)
  {
    var=var+1;
    if (var>3) var=0 ;
    display.setCursor(80,0);
    clearText(3);
    if (var==0)  
    {
      display.println("RCV");
      SPC_start_flag = 0;
      if (VLT_start_flag == 1)
      {
        VLT_start_flag = 0;
        VoltDivider=EEPROM.read(5);
      }
    }
    if (var==1) 
    {
      display.println("SPC");
      RCV_start_flag = 0;
    }
    if (var==2)
    {
      display.println("SCN");
      SPC_start_flag = 0;
      RCV_start_flag = 0;
    }
    if (var==3)  display.println("VLT");
    short_bip();
    display.display();
    delay(700);  //ХЗ зачем задержка т.к. обращения к приемнику нет можно убрать. Скорее всего она для удобства пользования при нажатии кнопок, если убрать то переключение будет мгновенно и их не отследить
  };
  
  switch (var)
  {
    case 0:
    if (RCV_start_flag == 0)           //Что бы очищать экран всего 1 раз при переходе в режим RCV пришлось ввести это if с флагом
    {
      display.setCursor(0,0);  //***Выставляем позицию курсора
      display.print("FREQ: "); //***Пишем
      display.setCursor(0, 15);       //Выставляем позицию курсора
      display.print("RSSI: ");      //Пишем
      display.setCursor(0, 30);       //Выставляем позицию курсора
      display.print("VOLT: ");        //Пишем
      RCV_start_flag = 1;
    }
    sval=0;
    for ( byte i = 0; i < 10; i++)
    {
      sval = sval + analogRead(Rssiin);
      delay (5);
    }
    if (Freguency <5500) Freguency=5999;
    if (Freguency >6000) Freguency=5501;
    if (digitalRead(Bolche)==LOW or digitalRead(Menche)==LOW)
    {
      n=n+1;
//      shorted_bip();
      if (digitalRead(Bolche)==LOW and n<15) Freguency=Freguency+2;
      if (digitalRead(Bolche)==LOW and n>=15) Freguency=Freguency+10;
     
      if (digitalRead(Menche)==LOW and n<15 )  Freguency=Freguency-2;
      if (digitalRead(Menche)==LOW and n>=15 )  Freguency=Freguency-10;
      prog_freg();
    }
    else
    {
      n=0;
    }
    display.setCursor(36,0);  //Выставляем позицию курсора
    clearText(4);            //Следующие 4 символа очищаем
    display.print(Freguency);//И на их место пишем частоту
    
    if(LowBat_flag != 0)     //Мигающий текст напряжения батареи если батарея разряжена
    {
      if(LowBat_flag & 1) display.setTextColor(BLACK, WHITE); // 'inverted' text
      LowBat_flag++;
    }
    display.setCursor(36, 30);       //Выставляем позицию курсора 
    clearText(5);                   //Следующие 5 символов очищаем
    display.print(volt);//И на их место пишем напряжение
    if(LowBat_flag % 2 == 0) display.setTextColor(WHITE);
    
    display.setCursor(80, 30);       //Выставляем позицию курсора 
    clearText(2);                   //Следующие 2 символа очищаем
    display.print(nS);
    display.print("S");
    
///////////////////////////////////////////////////////////////////
//Высчитываем RSSI
    if (sval>1400)
    {
      display.setCursor(36, 15);       //Выставляем позицию курсора
      clearText(4);                 //Следующие 4 символа очищаем
      display.print(((sval-1400)/4));
      byte L=(sval-1380)/15;
      if (L>127) L=127;
      display.fillRect(0, 45, 127, 15, 0);
      display.fillRect(0, 45, L, 15, 1);
      display.display();
    }
    else
    {
      display.setCursor(36, 15);       //Выставляем позицию курсора
      clearText(4);                 //Следующие 4 символа очищаем
      display.print("0");
      display.fillRect(0, 45, 127, 15, 0);
      display.display();
    };
    
    if (digitalRead(Vvod)==LOW)
    {
      short_bip();
      EEPROM.write(0, DelitelL);
      EEPROM.write(1, DelitelH);
      delay(3000);
    };

    delay(200);

    break;
    
    case 1:
///////////////////////////////////////////////////////////////////
//добавилось Очистка поля для диаграммы
    if (SPC_start_flag == 0)           //Что быочищать экран всего 1 раз при переходе в режим SPC пришлось ввести это if с флагом
    {
      display.clearDisplay();
      display.setCursor(80,0);
      display.println("SPC");
      display.setCursor(0,0);  //***Выставляем позицию курсора
      display.print("FREQ: "); //***Пишем
      SPC_start_flag = 1;
    }

    for ( byte i = 0; i < 128; i++)//перебор частот с шагом 4МГц, режим спектроанализатора
    {
      Freguency = 5495+4*i;
      prog_freg();//Управление приемником
      display.setCursor(36,0);  //***Выставляем позицию курсора
      clearText(4);            //***Следующие 4 символа очищаем
      display.print(Freguency);//***И на их место пишем частоту
      
      if (digitalRead(Bolche)==LOW)      
      delay (500);
     
///////////////////////////////////////////////////////////////////
//Не понимаю смысла этой задержки т.к. выше есть, пусть будет
      delay (20);
      sval=0;
      for ( byte u = 0; u < 10; u++)             //Читаем RSSI 10 раз с накоплением
      {
        sval = sval + analogRead(Rssiin);
        delay (5);
      }; 
/*По даташиту на чип RSSI=0.5-1.1V, что соответствует при 3,3В питании и 10 битном АЦП
3,3/1024=0,003В/бит
0,5/(3,3/1024)=155 бит
1,1/(3,3/1024)=341 бит
Итого при накоплении 10ти измерений имеем 1550 min (т.е. не 1280, но практический результат говорит что минимум 1280) и 3410 max.
*/      
      if (sval<1280) sval=1280;
//      spec = (sval-1280)/39,4;    //подгоняем под высоту столбца 54 точки max (по рассчетам должно получиться не более (3410-1280)/39,4=54,06)
      spec = (sval-1280)/40;    //подгоняем под высоту столбца 54 точки max (по рассчетам должно получиться не более (3410-1280)/40=53,25)
      column=i;                        //Номер столбца
      if (spec > 54) spec = 54;               //Высота столбца, если больше чем можно отрисовать то обрезаем
      display.drawFastVLine(column, 10, 54, 0);   //при отрисовке линии, при указании ее длины, даже если поставить координату в 0,0, то длина линии считается с единицы. т.е. линия начинающаяся с 0,0 длиной 64 по вертикали займет весь экран, а 63 на 1 пиксель меньше. Я считал что длина линии считается с 0.
      display.drawFastVLine(column, 64-spec, spec, 1);
      column=i+1;                      //Увеличиваем номер столбца для отрисовки
      display.drawFastVLine(column, 10, 54, 0);//и очищаем его, подготавливая к рисованию следующего
      display.display();

      if (digitalRead(Regim)==LOW)
      {
        short_bip();
        var=0;
        DelitelL= EEPROM.read(0);
        DelitelH= EEPROM.read(1);
        Freguency= (DelitelH *32 + DelitelL)*2 +479;
        prog_freg();
        
        for ( byte m = 0; m < 128; m++)  //очищаем график
        {
          column=m;
          display.drawFastVLine(column, 10, 54, 0);
 //         для ускорения отрисовка результата по 2 отсчета
 //         if (m & 1) display.display(); // отрисовка по нечетным
          if (m % 2 == 0) display.display(); // отрисовка по четным
        };
        goto prer;
      };
    };
    prer:
    break;
 
    case 2:  //кейс готов, больше не трогать, вылизан. добавлен выход из режима по нажатию кнопки режим как выход из SPC
    display.clearDisplay();
    display.setCursor(80,0);
    display.println("SCN");
    display.setCursor(0,0);  //***Выставляем позицию курсора
    display.print("FREQ: "); //***Пишем
    display.setCursor(0, 15);       //Выставляем позицию курсора
    display.print("RSSI: ");      //Пишем
    
    sval=0;
    RSSI=0;
    for ( byte i = 0; i < 249; i++)
    {
      Freguency = 5501+2*i;
      prog_freg();
      display.setCursor(36,0);  //Выставляем позицию курсора
      clearText(4);            //Следующие 4 символа очищаем
      display.print(Freguency);//И на их место пишем частоту
      display.setCursor(36, 15);       //Выставляем позицию курсора
      clearText(4);                 //Следующие 4 символа очищаем
      sval =analogRead(Rssiin);
      display.print(sval);
      display.display();
      if (sval > RSSI )
      {
        RSSI=sval;
        MAXi=i;
      };
      if (digitalRead(Regim)==LOW)
      {
        short_bip();
        DelitelL= EEPROM.read(0);
        DelitelH= EEPROM.read(1);
        Freguency= (DelitelH *32 + DelitelL)*2 +479;
        delay(700);
        goto prer1;
      }
    }
    Freguency = 5501+2*MAXi;
    prer1:
    prog_freg();
    var=0;
    break;
    
    case 3:
    if (VLT_start_flag == 0)
    {
      display.clearDisplay();
      display.setCursor(80,0);
      display.println("VLT");
      display.setCursor(0,30);
      display.print("VOLT: ");
      VLT_start_flag = 1;
    }

    if (VoltDivider <1) VoltDivider=255;
    if (VoltDivider >255) VoltDivider=1;  
    if (digitalRead(Bolche)==LOW or digitalRead(Menche)==LOW)
    {
      n=n+1;
      
      if (digitalRead(Menche)==LOW and n<15) VoltDivider=VoltDivider+1;
      if (digitalRead(Menche)==LOW and n>=15) VoltDivider=VoltDivider+10;
     
      if (digitalRead(Bolche)==LOW and n<15) VoltDivider=VoltDivider-1;
      if (digitalRead(Bolche)==LOW and n>=15) VoltDivider=VoltDivider-10;
    }
    else
    {
      n=0;
    }
  
    display.setCursor(36,30);
    clearText(8);
    display.print(volt); 
    display.setCursor(80,30);
    display.print(nS);
    display.print("S");
    
    // дальше 4 строки для отладки, можно убрать
    display.setCursor(0,45);
    clearText(18);
    display.print("VoltDivider = ");
    display.print(VoltDivider);
    
    display.display();

    if (digitalRead(Vvod)==LOW)
    {
      EEPROM.write(5, VoltDivider);
      delay(3000);
    }
    break;
  }
}

void prog_freg (void)//***Управление приемником
{  
  Delitel=(Freguency -479)/2;
  DelitelH=Delitel>>5;
  DelitelL=Delitel &0x1F;
  data0=DelitelL *32 +17;
  data1=DelitelH *16 + DelitelL /8;
  data2=DelitelH /16;

  digitalWrite(SSP,LOW);
  SPI.transfer(data0);
  SPI.transfer(data1);
  SPI.transfer(data2);
  SPI.transfer(data3);
  digitalWrite(SSP,HIGH);
}

static const byte ASCII[][5] ={
{0x00, 0x00, 0x00, 0x00, 0x00} // 20
,{0x00, 0x00, 0x5f, 0x00, 0x00} // 21 !
,{0x00, 0x07, 0x00, 0x07, 0x00} // 22 "
,{0x14, 0x7f, 0x14, 0x7f, 0x14} // 23 #
,{0x24, 0x2a, 0x7f, 0x2a, 0x12} // 24 $
,{0x23, 0x13, 0x08, 0x64, 0x62} // 25 %
,{0x36, 0x49, 0x55, 0x22, 0x50} // 26 &
,{0x00, 0x05, 0x03, 0x00, 0x00} // 27 '
,{0x00, 0x1c, 0x22, 0x41, 0x00} // 28 (
,{0x00, 0x41, 0x22, 0x1c, 0x00} // 29 )
,{0x14, 0x08, 0x3e, 0x08, 0x14} // 2a *
,{0x08, 0x08, 0x3e, 0x08, 0x08} // 2b +
,{0x00, 0x50, 0x30, 0x00, 0x00} // 2c ,
,{0x08, 0x08, 0x08, 0x08, 0x08} // 2d -
,{0x00, 0x60, 0x60, 0x00, 0x00} // 2e .
,{0x20, 0x10, 0x08, 0x04, 0x02} // 2f /
,{0x3e, 0x51, 0x49, 0x45, 0x3e} // 30 0
,{0x00, 0x42, 0x7f, 0x40, 0x00} // 31 1
,{0x42, 0x61, 0x51, 0x49, 0x46} // 32 2
,{0x21, 0x41, 0x45, 0x4b, 0x31} // 33 3
,{0x18, 0x14, 0x12, 0x7f, 0x10} // 34 4
,{0x27, 0x45, 0x45, 0x45, 0x39} // 35 5
,{0x3c, 0x4a, 0x49, 0x49, 0x30} // 36 6
,{0x01, 0x71, 0x09, 0x05, 0x03} // 37 7
,{0x36, 0x49, 0x49, 0x49, 0x36} // 38 8
,{0x06, 0x49, 0x49, 0x29, 0x1e} // 39 9
,{0x00, 0x36, 0x36, 0x00, 0x00} // 3a :
,{0x00, 0x56, 0x36, 0x00, 0x00} // 3b ;
,{0x08, 0x14, 0x22, 0x41, 0x00} // 3c <
,{0x14, 0x14, 0x14, 0x14, 0x14} // 3d =
,{0x00, 0x41, 0x22, 0x14, 0x08} // 3e >
,{0x02, 0x01, 0x51, 0x09, 0x06} // 3f ?
,{0x32, 0x49, 0x79, 0x41, 0x3e} // 40 @
,{0x7e, 0x11, 0x11, 0x11, 0x7e} // 41 A
,{0x7f, 0x49, 0x49, 0x49, 0x36} // 42 B
,{0x3e, 0x41, 0x41, 0x41, 0x22} // 43 C
,{0x7f, 0x41, 0x41, 0x22, 0x1c} // 44 D
,{0x7f, 0x49, 0x49, 0x49, 0x41} // 45 E
,{0x7f, 0x09, 0x09, 0x09, 0x01} // 46 F
,{0x3e, 0x41, 0x49, 0x49, 0x7a} // 47 G
,{0x7f, 0x08, 0x08, 0x08, 0x7f} // 48 H
,{0x00, 0x41, 0x7f, 0x41, 0x00} // 49 I
,{0x20, 0x40, 0x41, 0x3f, 0x01} // 4a J
,{0x7f, 0x08, 0x14, 0x22, 0x41} // 4b K
,{0x7f, 0x40, 0x40, 0x40, 0x40} // 4c L
,{0x7f, 0x02, 0x0c, 0x02, 0x7f} // 4d M
,{0x7f, 0x04, 0x08, 0x10, 0x7f} // 4e N
,{0x3e, 0x41, 0x41, 0x41, 0x3e} // 4f O
,{0x7f, 0x09, 0x09, 0x09, 0x06} // 50 P
,{0x3e, 0x41, 0x51, 0x21, 0x5e} // 51 Q
,{0x7f, 0x09, 0x19, 0x29, 0x46} // 52 R
,{0x46, 0x49, 0x49, 0x49, 0x31} // 53 S
,{0x01, 0x01, 0x7f, 0x01, 0x01} // 54 T
,{0x3f, 0x40, 0x40, 0x40, 0x3f} // 55 U
,{0x1f, 0x20, 0x40, 0x20, 0x1f} // 56 V
,{0x3f, 0x40, 0x38, 0x40, 0x3f} // 57 W
,{0x63, 0x14, 0x08, 0x14, 0x63} // 58 X
,{0x07, 0x08, 0x70, 0x08, 0x07} // 59 Y
,{0x61, 0x51, 0x49, 0x45, 0x43} // 5a Z
,{0x00, 0x7f, 0x41, 0x41, 0x00} // 5b [
,{0x02, 0x04, 0x08, 0x10, 0x20} // 5c ¥
,{0x00, 0x41, 0x41, 0x7f, 0x00} // 5d ]
,{0x04, 0x02, 0x01, 0x02, 0x04} // 5e ^
,{0x40, 0x40, 0x40, 0x40, 0x40} // 5f _
,{0x00, 0x01, 0x02, 0x04, 0x00} // 60 `
,{0x20, 0x54, 0x54, 0x54, 0x78} // 61 a
,{0x7f, 0x48, 0x44, 0x44, 0x38} // 62 b
,{0x38, 0x44, 0x44, 0x44, 0x20} // 63 c
,{0x38, 0x44, 0x44, 0x48, 0x7f} // 64 d
,{0x38, 0x54, 0x54, 0x54, 0x18} // 65 e
,{0x08, 0x7e, 0x09, 0x01, 0x02} // 66 f
,{0x0c, 0x52, 0x52, 0x52, 0x3e} // 67 g
,{0x7f, 0x08, 0x04, 0x04, 0x78} // 68 h
,{0x00, 0x44, 0x7d, 0x40, 0x00} // 69 i
,{0x20, 0x40, 0x44, 0x3d, 0x00} // 6a j
,{0x7f, 0x10, 0x28, 0x44, 0x00} // 6b k
,{0x00, 0x41, 0x7f, 0x40, 0x00} // 6c l
,{0x7c, 0x04, 0x18, 0x04, 0x78} // 6d m
,{0x7c, 0x08, 0x04, 0x04, 0x78} // 6e n
,{0x38, 0x44, 0x44, 0x44, 0x38} // 6f o
,{0x7c, 0x14, 0x14, 0x14, 0x08} // 70 p
,{0x08, 0x14, 0x14, 0x18, 0x7c} // 71 q
,{0x7c, 0x08, 0x04, 0x04, 0x08} // 72 r
,{0x48, 0x54, 0x54, 0x54, 0x20} // 73 s
,{0x04, 0x3f, 0x44, 0x40, 0x20} // 74 t
,{0x3c, 0x40, 0x40, 0x20, 0x7c} // 75 u
,{0x1c, 0x20, 0x40, 0x20, 0x1c} // 76 v
,{0x3c, 0x40, 0x30, 0x40, 0x3c} // 77 w
,{0x44, 0x28, 0x10, 0x28, 0x44} // 78 x
,{0x0c, 0x50, 0x50, 0x50, 0x3c} // 79 y
,{0x44, 0x64, 0x54, 0x4c, 0x44} // 7a z
,{0x00, 0x08, 0x36, 0x41, 0x00} // 7b {
,{0x00, 0x00, 0x7f, 0x00, 0x00} // 7c |
,{0x00, 0x41, 0x36, 0x08, 0x00} // 7d }
,{0x10, 0x08, 0x08, 0x10, 0x08} // 7e ←
,{0x78, 0x46, 0x41, 0x46, 0x78} // 7f →
};

void clearText(byte tlen)
{
  display.fillRect(display.getCursorX(), display.getCursorY(), tlen*6, 8, 0);
}

void BatMeasure()
{
  vval=0;
  for ( byte i = 0; i < 10; i++)
  {
    vval = vval + analogRead(Voltage);
    delay(2);
  }
  volt = vval/(VoltDivider+VoltConst);// VoltConst=431 - константа. Х=3.3*(3.03/16.8)=18.297 максимальное напряжение на входе 10230/18.297=559 559-128=431. для делителя 100кОм/22кОм по рассчетам при входном напряжении 16.8 после делителя будет 3.03В
  if (volt > 6.4 && volt < 8.4) nS=2;
  if (volt > 9.6 && volt < 12.6) nS=3;
  if (volt > 12.8 && volt < 16.8) nS=4;

  //если напряжение больше 6,6 но меньше 7 при батарее 2S и прошло больше 30 секунд с момента последнего писка, то снова пищим и обновляем old_millis
  if(nS == 2 && volt > 6.6 && volt < 7 && (millis()-old_millis) > 30000)
  {
    bip();
    old_millis = millis();
    LowBat_flag = 1;
  }                    //для отладки 10.5                             5000
  if(nS == 3 && volt > 9.9 && volt < 10.5 && (millis()-old_millis) > 30000)
  {
    bip();
    old_millis = millis();
    LowBat_flag = 1;
  }
  if(nS == 4 && volt > 13.2 && volt < 14 && (millis()-old_millis) > 30000)
  {
    bip();
    old_millis = millis();
    LowBat_flag = 1;
  }
  if(nS == 2 && volt < 6.6 && (millis()-old_millis) > 10000)
  {
    bip();
    old_millis = millis();
    LowBat_flag = 1;
  }
  if(nS == 3 && volt < 9.9 && (millis()-old_millis) > 10000)
  {
    bip();
    old_millis = millis();
    LowBat_flag = 1;
  }
  if(nS == 4 && volt < 13.2 && (millis()-old_millis) > 10000)
  {
    bip();
    old_millis = millis();
    LowBat_flag = 1;
  }  
}

void bip()
{
  tone(Buzzer, 3000, 300); //Самые громкие частоты 3000-4000
  delay(300);
  tone(Buzzer, 3500, 300); //Самые громкие частоты 3000-4000
  delay(300);
  tone(Buzzer, 4000, 300); //Самые громкие частоты 3000-4000
  delay(300);
}

void short_bip()
{
  tone(Buzzer, 4000, 100); //Самые громкие частоты 3000-4000
  delay(100);
}
// подумать о нужности этого, похоже не нужно
/*
void shorted_bip()
{
  tone(Buzzer, 4000, 100); //Самые громкие частоты 3000-4000
//  delay(100);
}*/
