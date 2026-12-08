#include <iostream>
#include "Spider.cpp"
#include <unistd.h>

using namespace std;

int main(int argc, char *argv[])
{
    Spider spider;

	cout << "Spider Init" << endl;
	spider.Init();
	
	cout << "Spider Standup" << endl;	
	spider.Standup();

	char cmd;
	int steps;
	while (true) {
		cout << "\nf = forward, b = back, g = fire, h = home, q = quit: ";
		cin >> cmd;
		if (cmd == 'q') break;
		if (cmd == 'f' || cmd == 'b') {
			cout << "Steps (2048 = one turn): ";
			cin >> steps;
			spider.TestStepper(steps, cmd == 'f' ? 1 : 0);
		}
		else if (cmd == 'g') spider.Fire();
		else if (cmd == 'h') spider.HomeStepper();
	}
	return 0;

	// while (true){
	// 	spider.PrintColor();
	// 	spider.ColorAction();
	// 	usleep(100000); // 100 ms 
	// }

	/*
	cout << "Waiting for Command..." << endl;
	bool done = false;
	while (!done)
	{
		char cmd_chr;
		cout << "Enter Next Command: ";
		cin >> cmd_chr;
		
		switch (cmd_chr)
		{
			case 'f':
				cout << "CMD_FORDWARD" << endl;
				spider.MoveForward();
				break;
			case 'b':
				cout << "CMD_BACKWARD" << endl;
				spider.MoveBackward();
				break;
			case 'r':
				cout << "CMD_RIGHT" << endl;
				spider.TurnRight();
				break;
			case 'l':
				cout << "CMD_LEFT" << endl;
				spider.TurnLeft();
				break;
			case 'q':
				cout << "CMD_SQUARE" << endl;
				spider.WalkSquare(4);
				break;
			case 's':
				cout << "CMD_STOP" << endl;
				done = true;
				break;
			default:
				cout << "IDLE or UNKNOWN COMMAND" << endl;
				break;
		}
	}
	*/
	return 0;
}
