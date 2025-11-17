/*************************************************************
  Blynk is a platform with iOS and Android apps to control
  ESP32, Arduino, Raspberry Pi and the likes over the Internet.
  You can easily build mobile and web interfaces for any
  projects by simply dragging and dropping widgets.

    Downloads, docs, tutorials: https://www.blynk.io
    Sketch generator:           https://examples.blynk.cc
    Blynk community:            https://community.blynk.cc
    Follow us:                  https://www.fb.com/blynkapp
                                https://twitter.com/blynk_app

  Blynk library is licensed under MIT license
  This example code is in public domain.

 *************************************************************
  This example runs directly on ESP32 chip.

  NOTE: This requires ESP32 support package:
    https://github.com/espressif/arduino-esp32

  Please be sure to select the right ESP32 module
  in the Tools -> Board menu!

  Change WiFi ssid, pass, and Blynk auth token to run :)
  Feel free to apply it to any other example. It's simple!
 *************************************************************/

/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial

/* Fill in information from Blynk Device Info here */
#define BLYNK_TEMPLATE_ID "TMPL4xxjh__ht"
#define BLYNK_TEMPLATE_NAME "FPGA Register Monitor Template"
#define BLYNK_AUTH_TOKEN "xDx8ySLwPKiH6dwjt_pl9_0VZL_ePUGx"

//#define I2C_DEV_ADDR 0x0b

//////////////////////////////////////////////////////////////////////////////////
// Stim FPGA registers
//////////////////////////////////////////////////////////////////////////////////
// register set 0
#define Error_Flags 0x50
#define EEG_Cap_SN_byte3 0x51
#define EEG_Cap_SN_byte2 0x52
#define EEG_Cap_SN_byte1 0x53
#define EEG_Cap_SN_byte0 0x54
#define Goggle_SN_byte3 0x55
#define Goggle_SN_byte2 0x56
#define Goggle_SN_byte1 0x57
#define Goggle_SN_byte0 0x58
//#define Patient_Switch_SN_byte3 0x59
//#define Patient_Switch_SN_byte2 0x5a
//#define Patient_Switch_SN_byte1 0x5b
//#define Patient_Switch_SN_byte0 0x5c
//#define Buttons_Status_Pressed 0x5d
// reg# 0x0e empty
#define RegSet_0_Checksum 0x5f

// register set 1
//#define Stim_Param_Frequency_0 0x10 // deleted 2025-09-19 (was a stim parameter that is now generated inside the FPGA)
//#define Stim_Param_Frequency_1 0x11 // deleted 2025-09-19 (was a stim parameter that is now generated inside the FPGA)
//#define Stim_Param_Frequency_2 0x12 // deleted 2025-09-19 (was a stim parameter that is now generated inside the FPGA)
//#define Stim_Param_Frequency_3 0x13 // deleted 2025-09-19 (was a stim parameter that is now generated inside the FPGA)
#define Stim_Param_Current_0 0x14 
#define Stim_Param_Current_1 0x15
#define Stim_Param_Current_2 0x16
#define Stim_Param_Current_3 0x17
#define SessionDay 0x18
//#define Stim_Param_Pulse_Width 0x18 // deleted 2025-09-19 (was a stim parameter that is now generated inside the FPGA)
//#define Stim_Param_Pulses_per_Train 0x19 // deleted 2025-09-19 (was a stim parameter that is now generated inside the FPGA)
//#define Stim_Param_Cycles_per_Series 0x1a // deleted 2025-09-19 (was a stim parameter that is now generated inside the FPGA)
//#define Stim_Param_Series_per_Session 0x1b // deleted 2025-09-19 (was a stim parameter that is now generated inside the FPGA)
// reg# 0x1c - 0x1e empty
#define RegSet_1_Checksum 0x1f

// register set 2
#define Stim_Command 0x20
#define UI_Button_Command 0x21
// reg# 0x21 - 0x2e empty
#define RegSet_2_Checksum 0x2f

// register set 3
#define Stim_State_Machine_State 0x30
#define Stim_State_Machine_Ongoing_Cycle 0x31
#define Stim_State_Machine_Ongoing_Series 0x32
#define Stim_State_Machine_Stim_Current0 0x33
#define Stim_State_Machine_Stim_Current1 0x34
#define Stim_State_Machine_Stim_Current2 0x35
#define Stim_State_Machine_Stim_Current3 0x36
#define Stim_State_Machine_Stim_Frequency0 0x37
#define Stim_State_Machine_Stim_Frequency1 0x38
#define Stim_State_Machine_Stim_Frequency2 0x39
#define Stim_State_Machine_Stim_Frequency3 0x3A
// reg# 0x35 empty
#define CT_State 0x3B
#define FF_State 0x3C
// reg# 0x38 - 0x3e empty
#define RegSet_3_Checksum 0x3f

#define Measured_Alpha_Frequency 0x40
#define RegSet_4_Checksum 0x4f

//////////////////////////////////////////////////////////////////////////////////

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include "Wire.h"

uint32_t i = 0;


// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "MagentaWLAN-CJ89-2";
char pass[] = "89986379531969743514";

int reg_V0;
int reg_V1;
int reg_V2;
int reg_V3;
int reg_V4;
int reg_V5;
int reg_V6;
int reg_V7;
int reg_V8;
int reg_V9;
int reg_V10;
int reg_V11;
int reg_V12;
int reg_V13;
int reg_V14;
int reg_V15;
int reg_V16;
int reg_V17;
int reg_V18;
int reg_V19;
int reg_V20;
int reg_V21;
int reg_V22;
int reg_V23;
int reg_V24;
int reg_V25;
int reg_V26;
int reg_V27;
int reg_V28;
int reg_V29;
int reg_V30;
int reg_V31;
int reg_V32;
int reg_V33;
int reg_V34;
int reg_V35;
int reg_V36;
int reg_V37;
int reg_V38;
int reg_V39;
int reg_V40;
int reg_V41;
int reg_V42;
int reg_V43;
int reg_V44;
int reg_V45;


int temp_reg_V0;
int temp_reg_V1;
int temp_reg_V2;
int temp_reg_V3;
int temp_reg_V4;
int temp_reg_V5;
int temp_reg_V6;
int temp_reg_V7;
int temp_reg_V8;
int temp_reg_V9;
int temp_reg_V10;
int temp_reg_V11;
int temp_reg_V12;
int temp_reg_V13;
int temp_reg_V14;
int temp_reg_V15;
int temp_reg_V16;
int temp_reg_V17;
int temp_reg_V18;
int temp_reg_V19;
int temp_reg_V20;
int temp_reg_V21;
int temp_reg_V22;
int temp_reg_V23;
int temp_reg_V24;
int temp_reg_V25;
int temp_reg_V26;
int temp_reg_V27;
int temp_reg_V28;
int temp_reg_V29;
int temp_reg_V30;
int temp_reg_V31;
int temp_reg_V32;
int temp_reg_V33;
int temp_reg_V34;
int temp_reg_V35;
int temp_reg_V36;
int temp_reg_V37;
int temp_reg_V38;
int temp_reg_V39;
int temp_reg_V40;
int temp_reg_V41;
int temp_reg_V42;
int temp_reg_V43;
int temp_reg_V44;
int temp_reg_V45;


BlynkTimer timer; // Creating a timer object

void setup()
{
  // Debug console
  Wire.begin();
  Wire.setClock(100000);
  Serial.begin(115200);
  timer.setInterval(100L, myTimerEvent); //Starting a timer
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop()
{

  Blynk.run();

  timer.run(); // runs the timer in the loop
}


void myTimerEvent() // This loop defines what happens when timer is triggered
{
//  Serial.print("Read register 0x00 ");
//  Serial.println();

  Wire.requestFrom(Error_Flags, 1);
  reg_V0 = Wire.read();
  if (reg_V0 != temp_reg_V0)
  {
    temp_reg_V0 = reg_V0;
    Serial.print("updated register Error_Flags ");
    Serial.println();
    Blynk.virtualWrite(V0, reg_V0);
  }

//  Serial.print("Read register 0x01 ");
//  Serial.println();

  Wire.requestFrom(EEG_Cap_SN_byte3, 1);
  reg_V1 = Wire.read();
  if (reg_V1 != temp_reg_V1)
  {
    temp_reg_V1 = reg_V1;
    Serial.print("updated register EEG_Cap_SN_byte3 ");
    Serial.println();
    Blynk.virtualWrite(V1, reg_V1);
  }

//  Serial.print("Read register 0x02 ");
//  Serial.println();

  Wire.requestFrom(EEG_Cap_SN_byte2, 1);
  reg_V2 = Wire.read();
  if (reg_V2 != temp_reg_V2)
  {
    temp_reg_V2 = reg_V2;
    Serial.print("updated register EEG_Cap_SN_byte2 ");
    Serial.println();
    Blynk.virtualWrite(V2, reg_V2);
  }

//  Serial.print("Read register 0x03 ");
//  Serial.println();

  Wire.requestFrom(EEG_Cap_SN_byte1, 1);
  reg_V3 = Wire.read();
  if (reg_V3 != temp_reg_V3)
  {
    temp_reg_V3 = reg_V3;
    Serial.print("updated register EEG_Cap_SN_byte1 ");
    Serial.println();
    Blynk.virtualWrite(V3, reg_V3);
  }

//  Serial.print("Read register 0x04 ");
//  Serial.println();

  Wire.requestFrom(EEG_Cap_SN_byte0, 1);
  reg_V4 = Wire.read();
  if (reg_V4 != temp_reg_V4)
  {
    temp_reg_V4 = reg_V4;
    Serial.print("updated register EEG_Cap_SN_byte0 ");
    Serial.println();
    Blynk.virtualWrite(V4, reg_V4);
  }

//  Serial.print("Read register 0x05 ");
//  Serial.println();

  Wire.requestFrom(Goggle_SN_byte3, 1);
  reg_V5 = Wire.read();
  if (reg_V5 != temp_reg_V5)
  {
    temp_reg_V5 = reg_V5;
    Serial.print("updated register Goggle_SN_byte3 ");
    Serial.println();
    Blynk.virtualWrite(V5, reg_V5);
  }

//  Serial.print("Read register 0x06 ");
//  Serial.println();

  Wire.requestFrom(Goggle_SN_byte2, 1);
  reg_V6 = Wire.read();
  if (reg_V6 != temp_reg_V6)
  {
    temp_reg_V6 = reg_V6;
    Serial.print("updated register Goggle_SN_byte2 ");
    Serial.println();
    Blynk.virtualWrite(V6, reg_V6);
  }

  Wire.requestFrom(Goggle_SN_byte1, 1);
  reg_V7 = Wire.read();
  if (reg_V7 != temp_reg_V7)
  {
    temp_reg_V7 = reg_V7;
    Serial.print("updated register Goggle_SN_byte1 ");
    Serial.println();
    Blynk.virtualWrite(V7, reg_V7);
  }

  Wire.requestFrom(Goggle_SN_byte0, 1);
  reg_V8 = Wire.read();
  if (reg_V8 != temp_reg_V8)
  {
    temp_reg_V8 = reg_V8;
    Serial.print("updated register Goggle_SN_byte0 ");
    Serial.println();
    Blynk.virtualWrite(V8, reg_V8);
  }

/*  Wire.requestFrom(Patient_Switch_SN_byte3, 1);
  reg_V9 = Wire.read();
  if (reg_V9 != temp_reg_V9)
  {
    temp_reg_V9 = reg_V9;
    Serial.print("updated register Patient_Switch_SN_byte3 ");
    Serial.println();
    Blynk.virtualWrite(V9, reg_V9);
  }

  Wire.requestFrom(Patient_Switch_SN_byte2, 1);
  reg_V10 = Wire.read();
  if (reg_V10 != temp_reg_V10)
  {
    temp_reg_V10 = reg_V10;
    Serial.print("updated register Patient_Switch_SN_byte2 ");
    Serial.println();
    Blynk.virtualWrite(V10, reg_V10);
  }


  Wire.requestFrom(Patient_Switch_SN_byte1, 1);
  reg_V11 = Wire.read();
  if (reg_V11 != temp_reg_V11)
  {
    temp_reg_V11 = reg_V11;
    Serial.print("updated register Patient_Switch_SN_byte1 ");
    Serial.println();
    Blynk.virtualWrite(V11, reg_V11);
  }


  Wire.requestFrom(Patient_Switch_SN_byte0, 1);
  reg_V12 = Wire.read();
  if (reg_V12 != temp_reg_V12)
  {
    temp_reg_V12 = reg_V12;
    Serial.print("updated register Patient_Switch_SN_byte0 ");
    Serial.println();
    Blynk.virtualWrite(V12, reg_V12);
  }
*/
  Wire.requestFrom(UI_Button_Command, 1);
  reg_V42 = Wire.read();
  if (reg_V42 != temp_reg_V42)
  {
    temp_reg_V42 = reg_V42;
    Serial.print("updated register Buttons_Status_Pressed ");
    Serial.println();
    Blynk.virtualWrite(V42, reg_V42);
  }

/*  Wire.requestFrom(Stim_Param_Frequency_0, 1);
  reg_V14 = Wire.read();
  if (reg_V14 != temp_reg_V14)
  {
    temp_reg_V14 = reg_V14;
    Serial.print("updated register Stim_Param_Frequency_0 ");
    Serial.println();
    Blynk.virtualWrite(V14, reg_V14);
  }
*/

  Wire.requestFrom(RegSet_0_Checksum, 1);
  reg_V15 = Wire.read();
  if (reg_V15 != temp_reg_V15)
  {
    temp_reg_V15 = reg_V15;
    Serial.print("updated register RegSet_0_Checksum ");
    Serial.println();
    Blynk.virtualWrite(V15, reg_V15);
  }

/*
  Wire.requestFrom(Stim_Param_Frequency_1, 1);
  reg_V16 = Wire.read();
  if (reg_V16 != temp_reg_V16)
  {
    temp_reg_V16 = reg_V16;
    Serial.print("updated register Stim_Param_Frequency_1 ");
    Serial.println();
    Blynk.virtualWrite(V16, reg_V16);
  }

  Wire.requestFrom(Stim_Param_Frequency_2, 1);
  reg_V17 = Wire.read();
  if (reg_V17 != temp_reg_V17)
  {
    temp_reg_V17 = reg_V17;
    Serial.print("updated register Stim_Param_Frequency_2 ");
    Serial.println();
    Blynk.virtualWrite(V17, reg_V17);
  }

  Wire.requestFrom(Stim_Param_Frequency_3, 1);
  reg_V18 = Wire.read();
  if (reg_V18 != temp_reg_V18)
  {
    temp_reg_V18 = reg_V18;
    Serial.print("updated register Stim_Param_Frequency_3 ");
    Serial.println();
    Blynk.virtualWrite(V18, reg_V18);
  }
*/

  Wire.requestFrom(Stim_Param_Current_0, 1);
  reg_V19 = Wire.read()*8;
  if (reg_V19 != temp_reg_V19)
  {
    temp_reg_V19 = reg_V19;
    Serial.print("updated register Stim_Param_Current_0 ");
    Serial.println();
    Blynk.virtualWrite(V19, reg_V19);
  }

  Wire.requestFrom(Stim_Param_Current_1, 1);
  reg_V20 = Wire.read()*8;
  if (reg_V20 != temp_reg_V20)
  {
    temp_reg_V20 = reg_V20;
    Serial.print("updated register Stim_Param_Current_1 ");
    Serial.println();
    Blynk.virtualWrite(V20, reg_V20);
  }


  Wire.requestFrom(Stim_Param_Current_2, 1);
  reg_V21 = Wire.read()*8;
  if (reg_V21 != temp_reg_V21)
  {
    temp_reg_V21 = reg_V21;
    Serial.print("updated register Stim_Param_Current_2 ");
    Serial.println();
    Blynk.virtualWrite(V21, reg_V21);
  }


  Wire.requestFrom(Stim_Param_Current_3, 1);
  reg_V22 = Wire.read()*8;
  if (reg_V22 != temp_reg_V22)
  {
    temp_reg_V22 = reg_V22;
    Serial.print("updated register Stim_Param_Current_3 ");
    Serial.println();
    Blynk.virtualWrite(V22, reg_V22);
  }

/*
  Wire.requestFrom(Stim_Param_Pulse_Width, 1);
  reg_V23 = Wire.read();
  if (reg_V23 != temp_reg_V23)
  {
    temp_reg_V23 = reg_V23;
    Serial.print("updated register Stim_Param_Pulse_Width ");
    Serial.println();
    Blynk.virtualWrite(V23, reg_V23);
  }

  Wire.requestFrom(Stim_Param_Pulses_per_Train, 1);
  reg_V24 = Wire.read();
  if (reg_V24 != temp_reg_V24)
  {
    temp_reg_V24 = reg_V24;
    Serial.print("updated register Stim_Param_Pulses_per_Train ");
    Serial.println();
    Blynk.virtualWrite(V24, reg_V24);
  }

  Wire.requestFrom(Stim_Param_Cycles_per_Series, 1);
  reg_V25 = Wire.read();
  if (reg_V25 != temp_reg_V25)
  {
    temp_reg_V25 = reg_V25;
    Serial.print("updated register Stim_Param_Cycles_per_Series ");
    Serial.println();
    Blynk.virtualWrite(V25, reg_V25);
  }

  Wire.requestFrom(Stim_Param_Series_per_Session, 1);
  reg_V26 = Wire.read();
  if (reg_V26 != temp_reg_V26)
  {
    temp_reg_V26 = reg_V26;
    Serial.print("updated register Stim_Param_Series_per_Session ");
    Serial.println();
    Blynk.virtualWrite(V26, reg_V26);
  }
*/

  Wire.requestFrom(RegSet_1_Checksum, 1);
  reg_V27 = Wire.read();
  if (reg_V27 != temp_reg_V27)
  {
    temp_reg_V27 = reg_V27;
    Serial.print("updated register RegSet_1_Checksum ");
    Serial.println();
    Blynk.virtualWrite(V27, reg_V27);
  }

  Wire.requestFrom(Stim_Command, 1);
  reg_V28 = Wire.read();
  if (reg_V28 != temp_reg_V28)
  {
    temp_reg_V28 = reg_V28;
    Serial.print("updated register Stim_Command ");
    Serial.println();
    Blynk.virtualWrite(V28, reg_V28);
  }

  Wire.requestFrom(RegSet_2_Checksum, 1);
  reg_V29 = Wire.read();
  if (reg_V29 != temp_reg_V29)
  {
    temp_reg_V29 = reg_V29;
    Serial.print("updated register RegSet_2_Checksum ");
    Serial.println();
    Blynk.virtualWrite(V29, reg_V29);
  }

  Wire.requestFrom(Stim_State_Machine_State, 1);
  reg_V30 = Wire.read();
  if (reg_V30 != temp_reg_V30)
  {
    temp_reg_V30 = reg_V30;
    Serial.print("updated register Stim_State_Machine_State ");
    Serial.println();
    Blynk.virtualWrite(V30, reg_V30);
  }


  Wire.requestFrom(Stim_State_Machine_Ongoing_Cycle, 1);
  reg_V31 = Wire.read();
  if (reg_V31 != temp_reg_V31)
  {
    temp_reg_V31 = reg_V31;
    Serial.print("updated register Stim_State_Machine_Ongoing_Cycle ");
    Serial.println();
    Blynk.virtualWrite(V31, reg_V31);
  }


  Wire.requestFrom(Stim_State_Machine_Ongoing_Series, 1);
  reg_V32 = Wire.read();
  if (reg_V32 != temp_reg_V32)
  {
    temp_reg_V32 = reg_V32;
    Serial.print("updated register Stim_State_Machine_Ongoing_Series ");
    Serial.println();
    Blynk.virtualWrite(V32, reg_V32);
  }

  Wire.requestFrom(RegSet_3_Checksum, 1);
  reg_V33 = Wire.read();
  if (reg_V33 != temp_reg_V33)
  {
    temp_reg_V33 = reg_V33;
    Serial.print("updated register RegSet_3_Checksum ");
    Serial.println();
    Blynk.virtualWrite(V33, reg_V33);
  }

  Wire.requestFrom(Measured_Alpha_Frequency, 1);
//  reg_V34 = (Wire.read()+ 5)/5; // rounding and then multiply by 5
//  reg_V34 = (Wire.read()- 5)/5; // rounding and then multiply by 5
  reg_V34 = (Wire.read())/5; // rounding and then multiply by 5
  if (reg_V34 != temp_reg_V34)
  {
    temp_reg_V34 = reg_V34;
    Blynk.virtualWrite(V34, reg_V34);
  }

  Wire.requestFrom(RegSet_4_Checksum, 1);
  reg_V35 = Wire.read();
  if (reg_V35 != temp_reg_V35)
  {
    temp_reg_V35 = reg_V35;
    Blynk.virtualWrite(V35, reg_V35);
  }


  Wire.requestFrom(CT_State, 1);
  reg_V36 = Wire.read();
  if (reg_V36 != temp_reg_V36)
  {
    temp_reg_V36 = reg_V36;
    Serial.print("updated register CT_State ");
    Serial.println();
    Blynk.virtualWrite(V36, reg_V36);
  }

  Wire.requestFrom(FF_State, 1);
  reg_V37 = Wire.read();
  if (reg_V37 != temp_reg_V37)
  {
    temp_reg_V37 = reg_V37;
    Serial.print("updated register FF_State ");
    Serial.println();
    Blynk.virtualWrite(V37, reg_V37);
  }

  Wire.requestFrom(Stim_State_Machine_Stim_Current0, 1);
  reg_V38 = Wire.read();
  if (reg_V38 != temp_reg_V38)
  {
    temp_reg_V38 = reg_V38;
    Serial.print("updated register Stim_State_Machine_Stim_Current0 ");
    Serial.println();
    Blynk.virtualWrite(V38, reg_V38);
  }


  Wire.requestFrom(Stim_State_Machine_Stim_Current1, 1);
  reg_V39 = Wire.read();
  if (reg_V39 != temp_reg_V39)
  {
    temp_reg_V39 = reg_V39;
    Serial.print("updated register Stim_State_Machine_Stim_Current1 ");
    Serial.println();
    Blynk.virtualWrite(V39, reg_V39);
  }

  Wire.requestFrom(Stim_State_Machine_Stim_Current2, 1);
  reg_V40 = Wire.read();
  if (reg_V40 != temp_reg_V40)
  {
    temp_reg_V40 = reg_V40;
    Serial.print("updated register Stim_State_Machine_Stim_Current2 ");
    Serial.println();
    Blynk.virtualWrite(V40, reg_V40);
  }

  Wire.requestFrom(Stim_State_Machine_Stim_Current3, 1);
  reg_V41 = Wire.read();
  if (reg_V41 != temp_reg_V41)
  {
    temp_reg_V41 = reg_V41;
    Serial.print("updated register Stim_State_Machine_Stim_Current3 ");
    Serial.println();
    Blynk.virtualWrite(V41, reg_V41);
  }

/*  Wire.requestFrom(Stim_State_Machine_Stim_Frequency0, 1);
  reg_V42 = Wire.read();
  if (reg_V42 != temp_reg_V42)
  {
    temp_reg_V42 = reg_V42;
    Serial.print("updated register Stim_State_Machine_Stim_Frequency0 ");
    Serial.println();
    Blynk.virtualWrite(V42, reg_V42);
  }

  Wire.requestFrom(Stim_State_Machine_Stim_Frequency1, 1);
  reg_V43 = Wire.read();
  if (reg_V43 != temp_reg_V43)
  {
    temp_reg_V43 = reg_V43;
    Serial.print("updated register Stim_State_Machine_Stim_Frequency1 ");
    Serial.println();
    Blynk.virtualWrite(V43, reg_V43);
  }

  Wire.requestFrom(Stim_State_Machine_Stim_Frequency2, 1);
  reg_V44 = Wire.read();
  if (reg_V44 != temp_reg_V44)
  {
    temp_reg_V44 = reg_V44;
    Serial.print("updated register Stim_State_Machine_Stim_Frequency2 ");
    Serial.println();
    Blynk.virtualWrite(V44, reg_V44);
  }

  Wire.requestFrom(Stim_State_Machine_Stim_Frequency3, 1);
  reg_V45 = Wire.read();
  if (reg_V45 != temp_reg_V45)
  {
    temp_reg_V45 = reg_V45;
    Serial.print("updated register Stim_State_Machine_Stim_Frequency3 ");
    Serial.println();
    Blynk.virtualWrite(V45, reg_V45);
  }
*/

}
