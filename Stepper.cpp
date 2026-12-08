#include "MMap.h"
#include <unistd.h>

#define STEPPER_BASE ( 0x000001A0 )
#define COLOR_BASE ( 0x00000190 )
#define BUSY_BIT 30
#define DIR_BIT 16
#define GO_BIT 17

// Must match step_timer - 125000 clocks at 50 MHz = 2500 us per step
#define STEP_TIME_US 2500

// About 2048 full steps per output-shaft turn
#define STEPS_PER_REV 2048

class Stepper {
	MMap* _mmio;
	int position; // net steps from where the motor was at power-up

public:
	Stepper(MMap* m) {
		_mmio = m;
		position = 0;
		_mmio->RegisterWrite(STEPPER_BASE, 0);   // idle: go = 0, no steps
	}

	// 1 while the motor is still moving
	bool IsBusy() {
		return (_mmio->RegisterRead(COLOR_BASE) >> BUSY_BIT) & 1;
	}

	// Move a number of steps (dir = 1 one way, dir = 0 the other way)
	// Waits until the move is finished
	void Move(int steps, int dir) {
		if (steps <= 0) return;
		if (steps > 0xFFFF) steps = 0xFFFF;

		unsigned int cmd = (steps & 0xFFFF) | ((dir & 1) << DIR_BIT);

		_mmio->RegisterWrite(STEPPER_BASE, cmd | (1 << GO_BIT)); // go = 1: load steps
		_mmio->RegisterWrite(STEPPER_BASE, cmd);                 // go = 0: start moving

		// Wait for busy to drop, with a timeout in case something is wrong
		long timeout_us = (long)steps * STEP_TIME_US + 500000;   // move time + 0.5 s
		long waited_us = 0;
		while (IsBusy() && waited_us < timeout_us) {
			usleep(1000);
			waited_us += 1000;
		}
		if (waited_us >= timeout_us)
			std::cout << "Stepper: timed out waiting for busy to clear" << std::endl;

        if (dir) {
            position += steps;
        }
        else{
            position -= steps;
        }
	}

	// Go back to the power-up position
	void Home() {
		if (position > 0){
            Move(position, 0);
        }
		else if (position < 0) {
            Move(-position, 1);
        }
	}

	// Pull the Nerf trigger, hold briefly, then release
	void Fire(int pullSteps = 512, int holdMs = 200) {
		Move(pullSteps, 1); // pull
		usleep(holdMs * 1000); // hold
		Move(pullSteps, 0); // release
	}

	int GetPosition() { 
        return position;
    }
};