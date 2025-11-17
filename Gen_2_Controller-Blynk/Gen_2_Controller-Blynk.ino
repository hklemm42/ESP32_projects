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
#define BLYNK_TEMPLATE_ID "TMPL4f6iH4dSo"
#define BLYNK_TEMPLATE_NAME "Gen 2 Controller Template"
#define BLYNK_AUTH_TOKEN "u0fX7Ha7H2HDwiCXAiXDIyvgKUr1F2_D"

#define I2C_DEV_ADDR 0x19

//////////////////////////////////////////////////////////////////////////////////
// Stim FPGA registers
//////////////////////////////////////////////////////////////////////////////////
// register set 0
#define Error_Flags 0x00
#define EEG_Cap_SN_byte3 0x01
#define EEG_Cap_SN_byte2 0x02
#define EEG_Cap_SN_byte1 0x03
#define EEG_Cap_SN_byte0 0x04
#define Goggle_SN_byte3 0x05
#define Goggle_SN_byte2 0x06
#define Goggle_SN_byte1 0x07
#define Goggle_SN_byte0 0x08
#define Patient_Switch_SN_byte3 0x09
#define Patient_Switch_SN_byte2 0x0a
#define Patient_Switch_SN_byte1 0x0b
#define Patient_Switch_SN_byte0 0x0c
#define Buttons_Status_Pressed 0x0d
// reg# 0x0e empty
#define RegSet_0_Checksum 0x0f

// register set 1
#define Stim_Param_Frequency_0 0x10
#define Stim_Param_Frequency_1 0x11
#define Stim_Param_Frequency_2 0x12
#define Stim_Param_Frequency_3 0x13
#define Stim_Param_Current_0 0x14
#define Stim_Param_Current_1 0x15
#define Stim_Param_Current_2 0x16
#define Stim_Param_Current_3 0x17
#define Stim_Param_Pulse_Width 0x18
#define Stim_Param_Pulses_per_Train 0x19
#define Stim_Param_Cycles_per_Series 0x1a
#define Stim_Param_Series_per_Session 0x1b
// reg# 0x1c - 0x1e empty
#define RegSet_1_Checksum 0x1f

// register set 2
#define Stim_Command 0x20
#define Button_Event 0x21
// reg# 0x22 - 0x2e empty
#define RegSet_2_Checksum 0x2f

// register set 3
#define Stim_State_Machine_State 0x30
#define Stim_State_Machine_Ongoing_Cycle 0x31
#define Stim_State_Machine_Ongoing_Series 0x32
#define Stim_State_Machine_Stim_Current 0x33
#define Stim_State_Machine_Stim_Frequency 0x34
// reg# 0x35 - 0x3e empty
#define RegSet_3_Checksum 0x3f

#define reg0x40_Measured_Alpha_Frequency 0x40
#define reg0x4f_RegSet_4_Checksum 0x4f


//////////////////////////////////////////////////////////////////////////////////



#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include "Wire.h"

uint32_t i = 0;
bool I2C_Master_Enable = false;

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "MagentaWLAN-CJ89-2";
char pass[] = "89986379531969743514";


//////////////////////////////////////////////////////////////////////////////////
// Blynk Data Streams - for read-only registers
//////////////////////////////////////////////////////////////////////////////////
int reg_V18;
int temp_reg_V18;
int reg_V19;
int temp_reg_V19;
int reg_V20;
int temp_reg_V20;
int reg_V21;
int temp_reg_V21;
int reg_V23;
int temp_reg_V23;
int reg_V24;
int temp_reg_V24;
int reg_V25;
int temp_reg_V25;
int reg_V26;
int temp_reg_V26;
int reg_V27;
int temp_reg_V27;
int reg_V28;
int temp_reg_V28;
int reg_V29;
int temp_reg_V29;
int reg_V30;
int temp_reg_V30;
int reg_V31;
int temp_reg_V31;
int reg_V32;
int temp_reg_V32;
int reg_V33;
int temp_reg_V33;
int reg_V34;
int temp_reg_V34;
int reg_V35;
int temp_reg_V35;
int reg_V36;
int temp_reg_V36;
int reg_V37;
int temp_reg_V37;
int reg_V38;
int temp_reg_V38;
int reg_V39;
int temp_reg_V39;
int reg_V40;
int temp_reg_V40;
int reg_V41;
int temp_reg_V41;
int reg_V42;
int temp_reg_V42;

//////////////////////////////////////////////////////////////////////////////////


BlynkTimer timer; // Creating a timer object




void setup()
{
  // Debug console
  Wire.begin();
  Serial.begin(115200);
  timer.setInterval(100L, myTimerEvent); //Starting a timer
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop()
{
  Blynk.run();

  timer.run(); // runs the timer in the loop
}

BLYNK_WRITE(V3)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Stim_Param_Frequency_0);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Stim_Param_Frequency_0");
  Serial.println();
}

BLYNK_WRITE(V4)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Stim_Param_Frequency_1);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Stim_Param_Frequency_1");
  Serial.println();
}

BLYNK_WRITE(V5)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Stim_Param_Frequency_2);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Stim_Param_Frequency_2");
  Serial.println();
}

BLYNK_WRITE(V6)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Stim_Param_Frequency_3);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Stim_Param_Frequency_3");
  Serial.println();
}

BLYNK_WRITE(V7)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Stim_Param_Current_0);
  Wire.write(param.asInt() / 8);
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Stim_Param_Current_0");
  Serial.println();
}

BLYNK_WRITE(V8)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Stim_Param_Current_1);
  Wire.write(param.asInt() / 8);
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Stim_Param_Current_1");
  Serial.println();
}

BLYNK_WRITE(V9)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Stim_Param_Current_2);
  Wire.write(param.asInt() / 8);
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Stim_Param_Current_2");
  Serial.println();
}

BLYNK_WRITE(V10)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Stim_Param_Current_3);
  Wire.write(param.asInt() / 8);
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Stim_Param_Current_3");
  Serial.println();
}

BLYNK_WRITE(V11)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Stim_Param_Pulse_Width);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Stim_Param_Pulse_Width");
  Serial.println();
}

BLYNK_WRITE(V12)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Stim_Param_Pulses_per_Train);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Stim_Param_Pulses_per_Train");
  Serial.println();
}

BLYNK_WRITE(V13)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Stim_Param_Cycles_per_Series);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Stim_Param_Cycles_per_Series");
  Serial.println();
}

BLYNK_WRITE(V14)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Stim_Param_Series_per_Session);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Stim_Param_Series_per_Session");
  Serial.println();
}

BLYNK_WRITE(V15)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(RegSet_1_Checksum);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register RegSet_1_Checksum");
  Serial.println();
}

BLYNK_WRITE(V16)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Stim_Command);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Stim_Command");
  Serial.println();
}

BLYNK_WRITE(V17)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(RegSet_2_Checksum);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register RegSet_2_Checksum");
  Serial.println();
}






BLYNK_WRITE(V0)
{
  // any code you place here will execute when the virtual pin value changes
  // execute this code if the switch widget is now ON
  Wire.beginTransmission(03);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing value 1 (V0)");
  Serial.println();
}

BLYNK_WRITE(V2)
{
  // any code you place here will execute when the virtual pin value changes
  // execute this code if the switch widget is now ON
  Wire.beginTransmission(13);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing value 2 (V2)");
  Serial.println();
}


BLYNK_WRITE(V42)
{
  // any code you place here will execute when the virtual pin value changes
  Wire.beginTransmission(Button_Event);
  Wire.write(param.asInt());
  uint8_t error = Wire.endTransmission(true);
  Serial.print(error);
  Serial.print("Blynk.Cloud is writing to register Button_Event");
  Serial.println();
}



BLYNK_WRITE(V1)
{
  // any code you place here will execute when the virtual pin value changes
  if (param.asInt() == 1)
  {
    I2C_Master_Enable = true;
//    // execute this code if the switch widget is now ON
//    Wire.beginTransmission(I2C_DEV_ADDR);
//    Wire.write(0x77);
//    uint8_t error = Wire.endTransmission(true);
//    Serial.print(error);
    Serial.print("Blynk.Cloud is setting the I2C master on");
    Serial.println();
  }
  else
  {
    I2C_Master_Enable = false;
    // execute this code if the switch widget is now OFF
//    Wire.beginTransmission(I2C_DEV_ADDR);
//    Wire.write(0x11);
//    uint8_t error = Wire.endTransmission(true);
//    Serial.print(error);
    Serial.print("Blynk.Cloud is setting the I2C master off");
    Serial.println();
  }
}

void myTimerEvent() // This loop defines what happens when timer is triggered
{
  if (I2C_Master_Enable)
  {
    Wire.requestFrom(Stim_State_Machine_State, 1);
    reg_V18 = Wire.read();
    if (reg_V18 != temp_reg_V18)
    {
      temp_reg_V18 = reg_V18;
      Blynk.virtualWrite(V18, reg_V18);
  
      Serial.print("Blynk.Cloud is reading from register Stim_State_Machine_State");
      Serial.println();
    }
  
    Wire.requestFrom(Stim_State_Machine_Ongoing_Cycle, 1);
    reg_V19 = Wire.read();
    if (reg_V19 != temp_reg_V19)
    {
      temp_reg_V19 = reg_V19;
      Blynk.virtualWrite(V19, reg_V19);
  
      Serial.print("Blynk.Cloud is reading from register Stim_State_Machine_Ongoing_Cycle");
      Serial.println();
    }
  
    Wire.requestFrom(Stim_State_Machine_Ongoing_Series, 1);
    reg_V20 = Wire.read();
    if (reg_V20 != temp_reg_V20)
    {
      temp_reg_V20 = reg_V20;
      Blynk.virtualWrite(V20, reg_V20);
  
      Serial.print("Blynk.Cloud is reading from register Stim_State_Machine_Ongoing_Series");
      Serial.println();
    }
  
    Wire.requestFrom(RegSet_3_Checksum, 1);
    reg_V21 = Wire.read();
    if (reg_V21 != temp_reg_V21)
    {
      temp_reg_V21 = reg_V21;
      Blynk.virtualWrite(V21, reg_V21);
  
      Serial.print("Blynk.Cloud is reading from register RegSet_3_Checksum");
      Serial.println();
    }
  
    Wire.requestFrom(Error_Flags, 1);
    reg_V23 = Wire.read();
    if (reg_V23 != temp_reg_V23)
    {
      temp_reg_V23 = reg_V23;
      Blynk.virtualWrite(V23, reg_V23);
  
      Serial.print("Blynk.Cloud is reading from register Error_Flags");
      Serial.println();
    }
  
    Wire.requestFrom(EEG_Cap_SN_byte3, 1);
    reg_V24 = Wire.read();
    if (reg_V24 != temp_reg_V24)
    {
      temp_reg_V24 = reg_V24;
      Blynk.virtualWrite(V24, reg_V24);
  
      Serial.print("Blynk.Cloud is reading from register EEG_Cap_SN_byte3");
      Serial.println();
    }
  
    Wire.requestFrom(EEG_Cap_SN_byte2, 1);
    reg_V25 = Wire.read();
    if (reg_V25 != temp_reg_V25)
    {
      temp_reg_V25 = reg_V25;
      Blynk.virtualWrite(V25, reg_V25);
  
      Serial.print("Blynk.Cloud is reading from register EEG_Cap_SN_byte2");
      Serial.println();
    }
  
    Wire.requestFrom(EEG_Cap_SN_byte1, 1);
    reg_V26 = Wire.read();
    if (reg_V26 != temp_reg_V26)
    {
      temp_reg_V26 = reg_V26;
      Blynk.virtualWrite(V26, reg_V26);
  
      Serial.print("Blynk.Cloud is reading from register EEG_Cap_SN_byte1");
      Serial.println();
    }
  
    Wire.requestFrom(EEG_Cap_SN_byte0, 1);
    reg_V27 = Wire.read();
    if (reg_V27 != temp_reg_V27)
    {
      temp_reg_V27 = reg_V27;
      Blynk.virtualWrite(V27, reg_V27);
  
      Serial.print("Blynk.Cloud is reading from register EEG_Cap_SN_byte0");
      Serial.println();
    }
  
    Wire.requestFrom(Goggle_SN_byte3, 1);
    reg_V28 = Wire.read();
    if (reg_V28 != temp_reg_V28)
    {
      temp_reg_V28 = reg_V28;
      Blynk.virtualWrite(V28, reg_V28);
  
      Serial.print("Blynk.Cloud is reading from register Goggle_SN_byte3");
      Serial.println();
    }
  
    Wire.requestFrom(Goggle_SN_byte2, 1);
    reg_V29 = Wire.read();
    if (reg_V29 != temp_reg_V29)
    {
      temp_reg_V29 = reg_V29;
      Blynk.virtualWrite(V29, reg_V29);
  
      Serial.print("Blynk.Cloud is reading from register Goggle_SN_byte2");
      Serial.println();
    }
  
    Wire.requestFrom(Goggle_SN_byte1, 1);
    reg_V30 = Wire.read();
    if (reg_V30 != temp_reg_V30)
    {
      temp_reg_V30 = reg_V30;
      Blynk.virtualWrite(V30, reg_V30);
  
      Serial.print("Blynk.Cloud is reading from register Goggle_SN_byte1");
      Serial.println();
    }
  
    Wire.requestFrom(Goggle_SN_byte0, 1);
    reg_V31 = Wire.read();
    if (reg_V31 != temp_reg_V31)
    {
      temp_reg_V31 = reg_V31;
      Blynk.virtualWrite(V31, reg_V31);
  
      Serial.print("Blynk.Cloud is reading from register Goggle_SN_byte0");
      Serial.println();
    }
  
    Wire.requestFrom(Patient_Switch_SN_byte3, 1);
    reg_V32 = Wire.read();
    if (reg_V32 != temp_reg_V32)
    {
      temp_reg_V32 = reg_V32;
      Blynk.virtualWrite(V32, reg_V32);
  
      Serial.print("Blynk.Cloud is reading from register Patient_Switch_SN_byte3");
      Serial.println();
    }
  
    Wire.requestFrom(Patient_Switch_SN_byte2, 1);
    reg_V33 = Wire.read();
    if (reg_V33 != temp_reg_V33)
    {
      temp_reg_V33 = reg_V33;
      Blynk.virtualWrite(V33, reg_V33);
  
      Serial.print("Blynk.Cloud is reading from register Patient_Switch_SN_byte2");
      Serial.println();
    }
  
    Wire.requestFrom(Patient_Switch_SN_byte1, 1);
    reg_V34 = Wire.read();
    if (reg_V34 != temp_reg_V34)
    {
      temp_reg_V34 = reg_V34;
      Blynk.virtualWrite(V34, reg_V34);
  
      Serial.print("Blynk.Cloud is reading from register Patient_Switch_SN_byte1");
      Serial.println();
    }
  
    Wire.requestFrom(Patient_Switch_SN_byte0, 1);
    reg_V35 = Wire.read();
    if (reg_V35 != temp_reg_V35)
    {
      temp_reg_V35 = reg_V35;
      Blynk.virtualWrite(V35, reg_V35);
  
      Serial.print("Blynk.Cloud is reading from register Patient_Switch_SN_byte0");
      Serial.println();
    }
  
    Wire.requestFrom(Buttons_Status_Pressed, 1);
    reg_V36 = Wire.read();
    if (reg_V36 != temp_reg_V36)
    {
      temp_reg_V36 = reg_V36;
      Blynk.virtualWrite(V36, reg_V36);
  
      Serial.print("Blynk.Cloud is reading from register Buttons_Status_Pressed");
      Serial.println();
    }
  
    Wire.requestFrom(RegSet_0_Checksum, 1);
    reg_V37 = Wire.read();
    if (reg_V37 != temp_reg_V37)
    {
      temp_reg_V37 = reg_V37;
      Blynk.virtualWrite(V37, reg_V37);
  
      Serial.print("Blynk.Cloud is reading from register RegSet_0_Checksum");
      Serial.println();
    }
  
    Wire.requestFrom(Stim_State_Machine_Stim_Current, 1);
    reg_V38 = Wire.read();
    if (reg_V38 != temp_reg_V38)
    {
      temp_reg_V38 = reg_V38;
      Blynk.virtualWrite(V38, reg_V38);
  
      Serial.print("Blynk.Cloud is reading from register Stim_State_Machine_Stim_Current");
      Serial.println();
    }
  
    Wire.requestFrom(Stim_State_Machine_Stim_Frequency, 1);
    reg_V39 = Wire.read();
    if (reg_V39 != temp_reg_V39)
    {
      temp_reg_V39 = reg_V39;
      Blynk.virtualWrite(V39, reg_V39);
  
      Serial.print("Blynk.Cloud is reading from register Stim_State_Machine_Stim_Frequency");
      Serial.println();
    }
  
    Wire.requestFrom(reg0x40_Measured_Alpha_Frequency, 1);
    reg_V40 = (Wire.read()+ 5)/5; // rounding and then multiply by 5
    if (reg_V40 != temp_reg_V40)
    {
      temp_reg_V40 = reg_V40;
      Blynk.virtualWrite(V40, reg_V40);
  
      Serial.print("Blynk.Cloud is reading from register reg0x40_Measured_Alpha_Frequency");
      Serial.println();
    }
  
    Wire.requestFrom(reg0x4f_RegSet_4_Checksum, 1);
    reg_V41 = Wire.read();
    if (reg_V41 != temp_reg_V41)
    {
      temp_reg_V41 = reg_V41;
      Blynk.virtualWrite(V41, reg_V41);
  
      Serial.print("Blynk.Cloud is reading from register reg0x4f_RegSet_4_Checksum");
      Serial.println();
    }
  }


}
