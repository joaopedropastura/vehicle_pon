#include <iostream>
#include "libnop/framework.h"  
#include "brake_sensor.h"
#include "speed_sensor.h"
#include "hazard_light.h"                                                           

int main() {                                                                              
    
    BrakeSensorFBE brakeSensor;
    SpeedSensorFBE speed;
    HazardLightFBE hazardLight;
    
    EmergencyBrakeRule emegency(hazardLight, speed, brakeSensor);

    for (int i = 0; i < 100; i++)
    {
        std::cout << "speed: " << i << " brake: " << i+30 << std::endl;
        speed.atSpeed->SetValue(i);
        brakeSensor.atBrakePercentage->SetValue(i+30);

    }

    
    return 0;                                                                             
}