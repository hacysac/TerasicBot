#include "MMap.h"
#include <iostream>
#include <string>

#define COLOR_SENSOR_BASE ( 0x00000190 ) //TODO
#define COLOR_THRESHOLD 30 //TODO

using namespace std;

class ColorSensor {
	MMap* _mmio;   

public:
	ColorSensor(MMap* m) {_mmio = m;}
    ~ColorSensor() {};

    int getColor(){
        int fullColor = _mmio->RegisterRead(COLOR_SENSOR_BASE);
        int red = fullColor & 0x3FF;
        int green = (fullColor >> 10) & 0x3FF;
        int blue = (fullColor >> 20) & 0x3FF;
        if (red > green && red > blue && red > COLOR_THRESHOLD){
            return 0; //red
        }
        if (green > red && green > blue && green > COLOR_THRESHOLD){
            return 1; //green
        }
        if (blue > red && blue > green && blue > COLOR_THRESHOLD){
            return 2; //blue
        }
        return -1; //none
    }
    
	string printColor() {
		int fullColor = _mmio->RegisterRead(COLOR_SENSOR_BASE);
        int red = fullColor & 0x3FF;
        int green = (fullColor >> 10) & 0x3FF;
        int blue = (fullColor >> 20) & 0x3FF;
        cout << "Red: " << red << ", Green: " << green << ", Blue: " << blue << endl;
	}
};