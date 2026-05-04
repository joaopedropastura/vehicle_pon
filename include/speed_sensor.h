#pragma once

#include "libnop/framework.h"

struct SpeedSensorFBE {
    NOP::SharedAttribute<int> atSpeed {NOP::BuildAttribute<int>(0)};
};