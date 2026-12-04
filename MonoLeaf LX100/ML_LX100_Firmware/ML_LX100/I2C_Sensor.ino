#include <Adafruit_Sensor.h>
#include <Adafruit_AHTX0.h>
#include <Adafruit_SHT31.h>
#include <Adafruit_BME680.h>
#include <Adafruit_SGP30.h>

Adafruit_AHTX0 aht_1, aht_2;

// Pass the TwoWire pointer in the constructor (requires updated Adafruit_SHT31)
Adafruit_SHT31 sht_1 = Adafruit_SHT31(&Wire);
Adafruit_SHT31 sht_2 = Adafruit_SHT31(&Wire1);

#define SEALEVELPRESSURE_HPA (1013.25)
Adafruit_BME680 bme_1(&Wire);
Adafruit_BME680 bme_2(&Wire1);

Adafruit_SGP30 sgp_1, sgp_2;

bool hasAHT_1 = false, hasAHT_2 = false;
bool hasSHT_1 = false, hasSHT_2 = false;
bool hasBME_1 = false, hasBME_2 = false;
bool hasSGP_1 = false, hasSGP_2 = false;

bool isAtDevice(TwoWire &bus, byte address) {
  bus.beginTransmission(address);
  return (bus.endTransmission() == 0);
}

void ScanBus() {
  // Scan Bus 1 (Wire)
  if(isAtDevice(Wire, 0x38)) {
    if (aht_1.begin(&Wire)) {
      hasAHT_1 = true;
      Bus_1 = "AHT10 / AHT20";
    }
  }

  if(isAtDevice(Wire, 0x44) || isAtDevice(Wire, 0x45)) {
    uint8_t addr = isAtDevice(Wire, 0x44) ? 0x44 : 0x45;
    if (sht_1.begin(addr)) {
      hasSHT_1 = true;
      Bus_1 = "SHT31 / SHT30";
    }
  }

  if(isAtDevice(Wire, 0x77) || isAtDevice(Wire, 0x76)) {
    uint8_t addr = isAtDevice(Wire, 0x77) ? 0x77 : 0x76;
    if (bme_1.begin(addr)) {
      hasBME_1 = true;
      Bus_1 = "BME680 / BME688";
      bme_1.setTemperatureOversampling(BME680_OS_8X);
      bme_1.setHumidityOversampling(BME680_OS_2X);
      bme_1.setPressureOversampling(BME680_OS_4X);
      bme_1.setIIRFilterSize(BME680_FILTER_SIZE_3);
      bme_1.setGasHeater(320, 150);
    }
  }

  if(isAtDevice(Wire,0x58)){
    if(sgp_1.begin(&Wire)){
      hasSGP_1 = true;
      Bus_1 = "SGP30";
    }
  }


  // Scan Bus 2 (Wire1)
  if(isAtDevice(Wire1, 0x38)) {
    if (aht_2.begin(&Wire1)) {
      hasAHT_2 = true;
      Bus_2 = "AHT10 / AHT20";
    }
  }

  if(isAtDevice(Wire1, 0x44) || isAtDevice(Wire1, 0x45)) {
    uint8_t addr = isAtDevice(Wire1, 0x44) ? 0x44 : 0x45;
    if (sht_2.begin(addr)) {
      hasSHT_2 = true;
      Bus_2 = "SHT31 / SHT30";
    }
  }

  if(isAtDevice(Wire1, 0x77) || isAtDevice(Wire1, 0x76)) {
    uint8_t addr = isAtDevice(Wire1, 0x77) ? 0x77 : 0x76;
    if(bme_2.begin(addr)) {
      hasBME_2 = true;
      Bus_2 = "BME680 / BME688";
      bme_2.setTemperatureOversampling(BME680_OS_8X);
      bme_2.setHumidityOversampling(BME680_OS_2X);
      bme_2.setPressureOversampling(BME680_OS_4X);
      bme_2.setIIRFilterSize(BME680_FILTER_SIZE_3);
      bme_2.setGasHeater(320, 150);
    }
  }

  if(isAtDevice(Wire1,0x58)){
    if(sgp_2.begin(&Wire1)){
      hasSGP_2 = true;
      Bus_2 = "SGP30";
    }
  }
}

void ReadData(){
  // Read Bus 1
  if(hasAHT_1){
    sensors_event_t hum,temp;
    aht_1.getEvent(&hum,&temp);
    temp_bus_1 = temp.temperature;
    hum_bus_1 = hum.relative_humidity;
  }

  if(hasSHT_1){
    temp_bus_1 = sht_1.readTemperature();
    hum_bus_1 = sht_1.readHumidity();
  }

  if(hasBME_1 && bme_1.performReading()){
    TVOC_bus_1 = bme_1.pressure / 100.0;
    /*
    if(!hasAHT_1 && !hasSHT_1){
      temp_bus_1 = bme_1.temperature;
      hum_bus_1 = bme_1.humidity;
    }*/
  }

  if(hasSGP_1 && sgp_1.IAQmeasure()){
    TVOC_bus_1 = sgp_1.TVOC; 
    CO2_bus_1 = sgp_1.eCO2;
  }

  // Read Bus 2
  if(hasAHT_2){
    sensors_event_t hum,temp;
    aht_2.getEvent(&hum,&temp);
    temp_bus_2 = temp.temperature;
    hum_bus_2 = hum.relative_humidity;
  }

  if(hasSHT_2){
    temp_bus_2 = sht_2.readTemperature();
    hum_bus_2 = sht_2.readHumidity();
  }

  if(hasBME_2 && bme_2.performReading()){
    TVOC_bus_2 = bme_2.pressure / 100.0;
  }
  
  if(hasSGP_2 && sgp_2.IAQmeasure()){
    TVOC_bus_2 = sgp_2.TVOC; 
    CO2_bus_2 = sgp_2.eCO2; 
  }

}