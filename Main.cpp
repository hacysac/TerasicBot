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

	while (true){
		//spider.PrintColor();
		spider.ColorAction();
	 	usleep(100000); // 100 ms 
	}

	return 0;
}
