#pragma once

#include <thread>
#include <chrono>
#include <iostream>                                                                                                                                                      
#include "libnop/framework.h"
#include "speed_sensor.h"
#include "brake_sensor.h"


struct HazardLightFBE 
{
    std::thread timerThread;                                                                                                                                             
    NOP::SharedAttribute<bool> atState{ NOP::BuildAttribute<bool>(false) };
    
    void timer() 
    {
        std::this_thread::sleep_for(std::chrono::seconds(10));
        atState->SetValue(false);
        std::cout << "Hazard Light OFF" << std::endl;
    };

    NOP::Method mtAlert{ METHOD(
        atState->SetValue(true);
        std::cout << "Hazard light ON" << std::endl;
        // timerThread = std::thread(&HazardLightFBE::timer, this);
    )};

    ~HazardLightFBE() {
        if (timerThread.joinable()) 
            timerThread.join();
    }
};


struct EmergencyBrakeRule 
{
    NOP::SharedPremise prBrakePercentage;
    NOP::SharedPremise prSpeed;

    NOP::SharedCondition cdEmergency;
    NOP::SharedInstigation inAlert;
    NOP::SharedAction acAlert;
    NOP::SharedRule rlEmergency;

    EmergencyBrakeRule(HazardLightFBE &hazardLight, SpeedSensorFBE &speed, BrakeSensorFBE &brake)
    {
        prSpeed = NOP::BuildPremise<int>(speed.atSpeed, 40, NOP::Greater());
        prBrakePercentage = NOP::BuildPremise<int>(brake.atBrakePercentage, 80, NOP::Greater());

        rlEmergency = NOP::BuildRule(
            NOP::BuildCondition<NOP::Conjunction>(
                prBrakePercentage, prSpeed
            ), 
            NOP::BuildAction(
                NOP::BuildInstigation(hazardLight.mtAlert)
            )
        );
    }
};