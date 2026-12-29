#pragma once
#include "openosc/measurement/dmm/function.hpp"

namespace openosc::dmm {
class Terminals {
public:
    static const char *forFunction(Function function) {
        if (function==Function::CurrentDc || function==Function::CurrentAc) return "COM+10A";
        if (function==Function::MilliampsDc || function==Function::MilliampsAc || function==Function::CurrentLoop) return "COM+mA";
        if (function==Function::Resistance) return "Resistance";
        if (function==Function::Continuity) return "Continuity";
        if (function==Function::Diode) return "Diode";
        if (function==Function::Capacitance) return "Capacitance";
        if (function==Function::Temperature) return "Temperature";        
        return function<Function::Unknown ? "COM+V" : "";
    }
};
} // namespace openosc::dmm
