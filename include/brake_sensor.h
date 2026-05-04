#pragma once

#include "libnop/framework.h"

struct BrakeSensorFBE {
    NOP::SharedAttribute<int> atBrakePercentage{ NOP::BuildAttribute<int>(0)};
};