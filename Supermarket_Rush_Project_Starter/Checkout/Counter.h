#pragma once
#include <string>
using namespace std; #pragma once

class Counter {
private:
	enum Type { Reg, Exp };
	Type CounterType;
	string OpenTime; //dummy variable for now
	int BreakAfter;
	int  BreakDuration;

};