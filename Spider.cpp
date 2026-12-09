#include "SpiderLeg.cpp"
#include "ColorSensor.cpp"
#include "Stepper.cpp"

#define Knee_Up_Base 60
#define Knee_Down_Base 45
#define HipF_Base -20
#define HipM_Base 0
#define HipB_Base 20
#define Ankle_Base 45

class Spider {
	typedef enum{
		LEG_RF,
		LEG_RM,
		LEG_RB,
		LEG_LF,
		LEG_LM,
		LEG_LB,
		LEG_NUM
	} LEG_ID;

	typedef enum{
		TRIPOD1,    //RF LM RB
		TRIPOD2,	//LF RM LB
		TRIPOD_NUM
	} TRIPOD_ID;

	typedef enum{
		FWD,
		BACK,
		LEFT,
		RIGHT,
		STOP
	} DIR;

	SpiderLeg *m_szLeg[LEG_NUM];
  
	TRIPOD_ID lastStep;
	DIR lastDir;
	MMap* _mmio;
	ColorSensor color_sensor;
	Stepper stepper;

public:

	Spider() : _mmio(new MMap()), color_sensor(_mmio), stepper(_mmio)
	{
		int szMotorID[] = {
			/* LEG_RF */ 0, 1, 2,
			/* LEG_RM */ 3, 4, 5,
			/* LEG_RB */ 6, 7, 8,
			/* LEG_LF */ 9, 10, 11,
			/* LEG_LM */ 12, 13, 14,
			/* LEG_LB */ 15, 16, 17};

		for (int i = 0; i < LEG_NUM; i++)
		{
			// Reverse the angles on all of the RHS motors
			m_szLeg[i] = new SpiderLeg(_mmio, szMotorID[i * 3], szMotorID[i * 3 + 1], szMotorID[i * 3 + 2], i == LEG_RF || i == LEG_RB || i == LEG_RM);
		}
		lastStep = TRIPOD2;
		lastDir = STOP;
	}

	~Spider() { for (int i = 0; i < LEG_NUM; i++)  delete m_szLeg[i]; }

	void Init()
	{
		// Init -- The servo angle needs to be explicitly set to 0.0 to enable.
		for (int i = 0; i < LEG_NUM; i++){
			m_szLeg[i]->MoveJoint(SpiderLeg::Hip, 0.0);
			m_szLeg[i]->MoveJoint(SpiderLeg::Knee, 0.0);
			m_szLeg[i]->MoveJoint(SpiderLeg::Ankle, 0.0);
			WaitReady();
		}
		WaitReady();
	}

	bool WaitReady()
	{
		bool bReady = false;
		while (!bReady) bReady = IsReady();
		return bReady;
	}

	bool IsReady()
	{
		bool bReady = true;
		for (int i = 0; i < LEG_NUM && bReady; i++)
			if (!m_szLeg[i]->IsReady()) bReady = false;
		return bReady;
	}

	void MoveForward()
	{
		if (lastDir == LEFT || lastDir == RIGHT){
			Reset();
		}
		if ((lastStep == TRIPOD2 && lastDir == FWD) || (lastStep == TRIPOD1 && lastDir == BACK)){
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base + 20, HipM_Base + 20, HipB_Base + 20);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base - 20, HipM_Base - 20, HipB_Base - 20);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
			lastStep = TRIPOD1;
		}else{
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base - 20, HipM_Base - 20, HipB_Base - 20);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base + 20, HipM_Base + 20, HipB_Base + 20);
			WaitReady();
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
			lastStep = TRIPOD2;
		}
		lastDir = FWD;
	}

	void MoveBackward()
	{
		if (lastDir == LEFT || lastDir == RIGHT){
			Reset();
		}
		if ((lastStep == TRIPOD1 && lastDir == FWD) || (lastStep == TRIPOD2 && lastDir == BACK)){
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base - 20, HipM_Base - 20, HipB_Base - 20);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base + 20, HipM_Base + 20, HipB_Base + 20);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
			lastStep = TRIPOD1;
		}else{
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base + 20, HipM_Base + 20, HipB_Base + 20);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base - 20, HipM_Base - 20, HipB_Base - 20);
			WaitReady();
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
			lastStep = TRIPOD2;
		}
		lastDir = BACK;
	}

	void TurnRight()
	{
		if (lastDir == FWD || lastDir == BACK){
			Reset();
		}
		if ((lastStep == TRIPOD2 && lastDir == RIGHT) || (lastStep == TRIPOD1 && lastDir == LEFT)){
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base - 20, HipM_Base + 20, HipB_Base - 20);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base - 20, HipM_Base + 20, HipB_Base - 20);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
			lastStep = TRIPOD1;
		}else{
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base + 20, HipM_Base - 20, HipB_Base + 20);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base + 20, HipM_Base - 20, HipB_Base + 20);
			WaitReady();
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
			lastStep = TRIPOD2;
		}
		lastDir = RIGHT;
	}

	void TurnLeft()
	{
		if (lastDir == FWD || lastDir == BACK){
			Reset();
		}
		if ((lastStep == TRIPOD1 && lastDir == RIGHT) || (lastStep == TRIPOD2 && lastDir == LEFT)){
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base + 20, HipM_Base - 20, HipB_Base + 20);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base + 20, HipM_Base - 20, HipB_Base + 20);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
			lastStep = TRIPOD1;
		}else{
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base - 20, HipM_Base + 20, HipB_Base - 20);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base - 20, HipM_Base + 20, HipB_Base - 20);
			WaitReady();
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
			lastStep = TRIPOD2;
		}
		lastDir = LEFT;
	}


	void MoveTripod(TRIPOD_ID Tripod, SpiderLeg::JOINT_ID Joint, float AngleF, float AngleM, float AngleB)
	{
		if (Tripod == 0){
			m_szLeg[LEG_RF]->MoveJoint(Joint, AngleF);
			m_szLeg[LEG_LM]->MoveJoint(Joint, AngleM);
			m_szLeg[LEG_RB]->MoveJoint(Joint, AngleB);
		}
		else{
			m_szLeg[LEG_LF]->MoveJoint(Joint, AngleF);
			m_szLeg[LEG_RM]->MoveJoint(Joint, AngleM);
			m_szLeg[LEG_LB]->MoveJoint(Joint, AngleB);
		}
	}

	// Walk a square: 4 sides, turning right at each corner.
	void WalkSquare(int sideSteps)
	{
		for (int side = 0; side < 4; side++)
		{
			for (int i = 0; i < sideSteps; i++)
				MoveForward();
			for (int i = 0; i < 4; i++)
				TurnRight();
		}
		Reset();
	}

	void Standup()
	{
		bool bSuccess;

		// Stand up  -- Adjust Hip

		float fszJoin0Angle[] = {HipF_Base, 0, HipB_Base,
								HipF_Base, 0, HipB_Base};
		for (int i = 0; i < LEG_NUM; i++)
			m_szLeg[i]->MoveJoint(SpiderLeg::Hip, fszJoin0Angle[i]);
		
		bSuccess = WaitReady();

		// Stand up  -- Adjust Knee ankle
		float KneeAngle = 90;
		const float AnkleAngle = 45.0;
		while (bSuccess && KneeAngle >= 45.0)
		{
			for (int i = 0; i < LEG_NUM; i++)
			{
				m_szLeg[i]->MoveJoint(SpiderLeg::Knee, KneeAngle);
				m_szLeg[i]->MoveJoint(SpiderLeg::Ankle, AnkleAngle);
			} 
			bSuccess = WaitReady();
			KneeAngle -= 1.0;
		}
		
		if (bSuccess) Reset();
	}

	void Reset()
	{
		float fszJoin0Angle[] = {HipF_Base, 0, HipB_Base,
								 HipF_Base, 0, HipB_Base};
		// Reset Hip Knee ankle
		for (int i = 0; i < LEG_NUM - 3; i++)
		{
			m_szLeg[i]->MoveJoint(SpiderLeg::Knee, Knee_Up_Base);
			m_szLeg[LEG_NUM - i - 1]->MoveJoint(SpiderLeg::Knee, Knee_Up_Base);
			m_szLeg[i]->MoveJoint(SpiderLeg::Hip, fszJoin0Angle[i]);
			m_szLeg[LEG_NUM - i - 1]->MoveJoint(SpiderLeg::Hip, fszJoin0Angle[LEG_NUM - i - 1]);
			m_szLeg[i]->MoveJoint(SpiderLeg::Ankle, Ankle_Base);
			m_szLeg[LEG_NUM - i - 1]->MoveJoint(SpiderLeg::Ankle, Ankle_Base);
			WaitReady();
			m_szLeg[i]->MoveJoint(SpiderLeg::Knee, Knee_Down_Base);
			m_szLeg[LEG_NUM - i - 1]->MoveJoint(SpiderLeg::Knee, Knee_Down_Base);
			WaitReady();
		}
		lastDir = STOP;
	}

	void Fire() { 
		stepper.Fire(); 
	}

	void TestStepper(int steps, int dir) { 
		stepper.Move(steps, dir); 
	}

	void HomeStepper() { 
		stepper.Home(); 
	}

	void PrintColor(){
		color_sensor.printColor();
	}

	void ColorAction(){
		int color = color_sensor.getColor();
		if (color == 0){
			stepper.Fire();
		}
		if (color == 1){
			MoveForward();
		}
		if (color == 2){
			MoveBackward();
		}
	}
};