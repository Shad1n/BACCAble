#include "uds_parameters.h"

/* The basic SHORT DISPLAY PARAMETERS' names */

/*
************************************************************************************
| Warning:	The float variables x/y used in this file are only compatible with    	|
|			the new Printf function introduced on 20/02/2026 (by @netzmark)			|
| This file will show incorrect values ​​when used with an older version of Printf.	|
************************************************************************************
*/

#if !defined(LARGE_DISPLAY)					//by @netzmark

	float dashboardParamCouple[2];

	uint8_t shownParamsArray[240];
	uint8_t params_setup_dashboardPageIndex=0;
	uint8_t total_pages_in_params_setup_dashboard_menu=0;

	uint8_t total_pages_in_dashboard_menu_gasoline=50;
	uint8_t total_pages_in_dashboard_menu_diesel=57;
	uint8_t currentParamElementSelection=0;
	
/*
Costruzione della stringa
buildLineWithFormat(template, power, torque, result);
*/

	const	uds_params_couple_element uds_params_array[2][60]={
				{ 	//Gasoline
					{.name="PWR: $3.1fHp $3.0fNm",					.udsParamId={1,		2		}}, //param couple: PWR and Torque
					{.name="OIL: $3.0f""\xB0""C W:$3.0f""\xB0""C",	.udsParamId={5,		42		}}, //param couple: OIL temp. and Water Temp.
					{.name="OIL: $1.2fbar $3.0f""\xB0""C",			.udsParamId={0,		5		}}, //param couple: OIL pressure and Oil Temp.
					{.name="OIL: $1.2fL $3.0f%",					.udsParamId={28,	31		}}, //param couple: OIL level and Oil Quality
					{.name="Oil: $2.0fmm $3.0f%",					.udsParamId={89,	31		}}, //param couple: OIL level(mm) and Oil Quality
					{.name="Oil: $1.2fL $2.0fmm",					.udsParamId={28,	89		}}, //param couple: OIL quantity(L) and Oil level(mm)
					{.name="BAT: $3.0f% $3.1fA",					.udsParamId={3,		4		}}, //param couple: BAT State Of Charge and current
					{.name="BAT: $2.1fV $3.1fA",					.udsParamId={35,	4		}}, //param couple: BAT voltage and current
					{.name="BAT: $2.1fV $3.0f%",					.udsParamId={35,	3		}}, //NEW param couple: BAT voltage and State Of Charge
					{.name="ICool: $3.0f/$3.0f""\xB0""C",			.udsParamId={23,	22		}}, //NEW param couple: Intercooler input/output  air temperature
					{.name="MF C4: $2.0f T:$3.0f",					.udsParamId={94,	90		}}, // @netzmark: Misfire cyl4 + Total C1-C4 (gasoline) /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="MF C3: $2.0f T:$3.0f",					.udsParamId={93,	90		}}, // @netzmark: Misfire cyl3 + Total C1-C4 (gasoline) /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="MF C2: $2.0f T:$3.0f",					.udsParamId={92,	90		}}, // @netzmark: Misfire cyl2 + Total C1-C4 (gasoline) /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="MF C1: $2.0f T:$3.0f",					.udsParamId={91,	90		}}, // @netzmark: Misfire cyl1 + Total C1-C4 (gasoline) /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="Msfrs total: $3.0f",					.udsParamId={90,	90		}}, // @netzmark: Total misfire C1-C4 (gasoline)
					{.name="MF: $2.0f/$2.0f/$2.0f/$2.0f", 			.udsParamId={255, 	255		}}, /* @Shadin: Four-cylinder Misfire page, appended for Flash index compatibility. */
					{.name="PWR: $3.1fHp",							.udsParamId={1,		1		}}, //Power
					{.name="TORQUE: $3.0fNm",						.udsParamId={2,		2		}}, //Torque
					{.name="Brake: $3.0f%", 						.udsParamId={18,	18		}}, /* @Shadin: Gaucho brake travel; append to preserve saved page IDs. */
					{.name="BATT.: $3.0f%",							.udsParamId={34,	34		}}, //Battery State Of Charge
					{.name="BATT.: $3.1fA",							.udsParamId={4,		4		}}, //Battery Current
					{.name="BATT.: $2.1fV",							.udsParamId={35,	35		}}, //Battery Voltage
					{.name="TURBO: $1.2fV",							.udsParamId={26,	26		}}, //Turbo Sensor Voltage
					{.name="CATAL.: $3.0f""\xB0""C",				.udsParamId={41,	41		}}, //catalytic converter temperature sensor
					{.name="EXHAUST GAS:$3.0f""\xB0""C",			.udsParamId={40,	40		}}, //Exaust gas temperature
					{.name="IC AirIn:  $3.0f""\xB0""C",				.udsParamId={23,	23		}}, //Intercooler input  air temperature
					{.name="IC AirOut: $3.0f""\xB0""C",				.udsParamId={22,	22		}}, //Intercooler output air temperature
					{.name="M/A OIL: $3.0f""\xB0""C",				.udsParamId={32,	32		}}, //Multiair Module Oil Temperature
					{.name="GEARBOX: $3.0f""\xB0""C",				.udsParamId={33,	33		}}, //Gearbox Temperature
					{.name="WATER: $3.0f" "\xB0""C",				.udsParamId={42,	42		}}, //water temperature
					{.name="OIL: $3.0f""\xB0""C",					.udsParamId={30,	30		}}, //Oil Temperature
					{.name="OIL qty: $1.2fL",						.udsParamId={28,	28		}}, //Oil Quantity
					{.name="OIL level: $2.1fmm",					.udsParamId={89,	89		}}, // @netzmark: Oil level
					{.name="OIL QUALY: $3.0f%",						.udsParamId={31,	31		}}, //Oil Quality
					{.name="OIL: $1.2fbar",							.udsParamId={29,	29		}}, //Oil Pressure
					{.name="A/C: $2.2fbar",							.udsParamId={36,	36		}}, //Air Conditioner Pressure
					{.name="RAIL: $4.2fbar",						.udsParamId={83,	83		}}, //NEW: Rail pressure
					{.name="BOOST: $1.2fbar",						.udsParamId={25,	25		}}, //Boost Pressure calculated from Absolute pressure
					{.name="BOOST ABS: $1.2fbar",					.udsParamId={24,	24		}}, //Boost Absolute Pressure
					{.name="SPEED: $3.0fkm/h",						.udsParamId={7,		7		}}, //Speed
					{.name="0-100: $2.2fs",							.udsParamId={9,		9		}}, //0-100km/h time statistic /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="100-200: $2.2fs",						.udsParamId={10,	10		}}, //100-200km/h time statistic /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="Best0-100:$2.2fs",						.udsParamId={11,	11		}}, //0-100km/h Best time statistic /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="B100-200: $2.2fs",						.udsParamId={12,	12		}}, //100-200km/h Best time statistic /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="GPF: $3.0f%",							.udsParamId={55,	55		}}, //NEW: DPF clogging percentage
					{.name="CUR. GEAR: $enum",						.udsParamId={6,		6		}}, //Current Gear
					{.name="Seatbelt Alarm:$enum",					.udsParamId={13,	13		}}, //SeatBelt Alarm
					{.name="Time ON: $6.0fmin",						.udsParamId={37,	37		}}, //Time Since engine on
					{.name="LAST PROG:$6.0fkm",						.udsParamId={27,	27		}}, //distance since last time odometer was zeroized
					{.name="RAM: $5.0fB",							.udsParamId={16,	16		}}, //Free RAM
//					{.name="OIL: $1.1fbar W:$3.0f""\xB0""C",		.udsParamId={0,		42		}}, //param couple: OIL pressure and Water Temp.
//					{.name="OVER RPM: $3.1fsec",					.udsParamId={38,	38		}}, //elapsed time in engine overspeed condition
//					{.name="OVER RPM: $6.0f",						.udsParamId={39,	39		}}, //number of times of engine overspeed condition
//					{.name="KNOCK: $4.3fmV ",						.udsParamId={43,	43		}}, //head knock sensor voltage
//					{.name="KEY ID: $4.0f  ",						.udsParamId={44,	44		}}, //inserted Key ID
//					{.name="SparkCYL1: $1.2fdeg",					.udsParamId={45,	45		}}, //Cylinder correction
//					{.name="SparkCYL2: $1.2fdeg",					.udsParamId={46,	46		}}, //Cylinder correction
//					{.name="SparkCYL3: $1.2fdeg",					.udsParamId={47,	47		}}, //Cylinder correction
//					{.name="SparkCYL4: $1.2fdeg",					.udsParamId={48,	48		}}, //Cylinder correction
//					{.name="DRIVE STYLE: $enum",					.udsParamId={15,	15		}}, //Drive Style

				},{ //diesel
					{.name="PWR: $3.1fHp $3.0fNm",					.udsParamId={1,		2		}}, //param couple: PWR and Torque
					{.name="OIL:$1.1fbar W:$3.0f""\xB0""C",			.udsParamId={0,		68		}}, //param couple: OIL pressure and Water Temp. /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="OIL: $1.2fbar $3.0f""\xB0""C",			.udsParamId={0,		5		}}, //param couple: OIL pressure and Oil Temp.
					{.name="OIL: $3.0f""\xB0""C W:$3.0f""\xB0""C",	.udsParamId={5,		68		}}, //param couple: OIL temp. and Water Temp.
					{.name="OIL: $2.0fmm $3.0f%",					.udsParamId={64,	63		}}, //param couple: OIL level and Oil Quality
					{.name="BAT: $3.0f% $3.1fA",					.udsParamId={3,		4		}}, //param couple: BAT State Of Charge and current
					{.name="BAT: $2.2fV $3.1fA",					.udsParamId={62,	4		}}, //param couple: BAT voltage and current /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="BAT: $2.2fV $3.0f%",					.udsParamId={62,	3		}}, //NEW param couple: BAT voltage and State Of Charge /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="DPF $3.0f% $3.0f""\xB0""C",				.udsParamId={55,	56		}}, //param couple: DPF clogging percentage and temperature
					{.name="REGEN: $3.0f% $3.0f""\xB0""C",			.udsParamId={57,	56		}}, //param couple: DPF regeneration progress percentage and temperature
					{.name="PWR: $3.1fHp",							.udsParamId={1,		1		}}, //Power
					{.name="TORQUE: $3.0fNm",						.udsParamId={2,		2		}}, //Torque
					{.name="Brake: $3.0f%", 						.udsParamId={18, 	18		}}, /* @Shadin: Gaucho brake travel; append to preserve saved page IDs. */
					{.name="DPF: $3.0f%",							.udsParamId={55,	55		}}, //DPF clogging percentage
					{.name="DPF: $3.0f""\xB0""C",					.udsParamId={56,	56		}}, //DPF Temperature
					{.name="DPF REGEN: $3.0f%",						.udsParamId={57,	57		}}, //DPF regeneration progress percentage
					{.name="REGEN: $enum",							.udsParamId={8,		8		}}, //DPF regeneration type
					{.name="LAST REG: $5.0fkm",						.udsParamId={58,	58		}}, //DPF last regeneration distance in km /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="TOT REGEN: $5.0f",						.udsParamId={59,	59		}}, //DPF total number of regenerations
					{.name="MEAN REG: $5.0fkm",						.udsParamId={60,	60		}}, //DPF mean regeneration distance in km /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="MEAN REGEN: $3.0fmin",					.udsParamId={61,	61		}}, //DPF mean regeneration duration in minutes
					{.name="BAT: $2.2fV",							.udsParamId={62,	62		}}, //Battery Voltage /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="BAT: $3.0f%",							.udsParamId={3,		3		}}, //Battery State Of Charge percentage
					{.name="BAT: $3.1fA",							.udsParamId={4,		4		}}, //Battery current
					{.name="OIL QUALY: $3.0f%",						.udsParamId={63,	63		}}, //Oil Quality
					{.name="OIL: $3.0f""\xB0""C",					.udsParamId={5,		5		}}, //Oil temperature
					{.name="OIL: $1.2fbar",							.udsParamId={0,		0		}}, //Oil pressure
					{.name="OIL: $2.0fmm",							.udsParamId={64,	64		}}, //Oil quantity in mm
					{.name="ADBLUE: $2.2fL",						.udsParamId={65,	65		}}, //Adblue quantity in Liters
					{.name="ADBLUE: $3.1f%",						.udsParamId={66,	66		}}, //Adblue quantity in percentage
					{.name="GEARBOX: $3.0f""\xB0""C",				.udsParamId={33,	33		}}, //gearbox temperature
					{.name="EXHAUST GAS: $3.0f""\xB0""C",			.udsParamId={67,	67		}}, //exhaust gas temperature (turbo input)
					{.name="CUR. GEAR: $enum",						.udsParamId={6,		6		}}, //current gear
					{.name="WATER: $3.0f""\xB0""C",					.udsParamId={68,	68		}}, //water temperature
					{.name="EGR CMD:$3.0f%",						.udsParamId={73,	73		}}, //EGR command
					{.name="EGR: $3.2f%",							.udsParamId={74,	74		}}, //EGR status /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="TURBO REQ: $2.1fbar",					.udsParamId={76,	76		}}, //Turbo Request pressure
					{.name="TURBO REQ: $3.2f%",						.udsParamId={77,	77		}}, //Turbo Request percentage
					{.name="TURBO: $3.2f""\xB0""C",					.udsParamId={78,	78		}}, //Turbo temperature
					{.name="TURBO: $1.2fbar",						.udsParamId={79,	79		}}, //Turbo pressure
					{.name="TURBO: $3.2f%",							.udsParamId={80,	80		}}, //Turbo percentage
					{.name="BOOST REQ:$2.2fbar",					.udsParamId={81,	81		}}, //Boost Request pressure /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="BOOST: $1.2fV",							.udsParamId={82,	82		}}, //Boost sensor voltage
					{.name="RAIL: $4.2fbar",						.udsParamId={83,	83		}}, //Rail pressure
					{.name="DIESEL: $3.0f""\xB0""C",				.udsParamId={84,	84		}}, //Diesel temperature
					{.name="ODOM.LAST: $5.0fkm",					.udsParamId={85,	85		}}, //Distance in km since last odometer reset
					{.name="A/C: $2.2fbar",							.udsParamId={86,	86		}}, //Air conditioner pressure
					{.name="FUEL: $2.2fL/h",						.udsParamId={87,	87		}}, //Fuel Consume /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="DEBIMETER: $2.2f""\xB0""C",				.udsParamId={88,	88		}}, //Debimeter temperature
					{.name="SPEED: $3.0fkm/h",						.udsParamId={7,		7		}}, //speed
					{.name="Seatbelt: $enum",						.udsParamId={13,	13		}}, //Seatbelt Alarm Status /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="0-100: $2.2fs",							.udsParamId={9,		9		}}, //0-100km/h Statistic /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="100-200: $2.2fs",						.udsParamId={10,	10		}}, //100-200km/h Statistic /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="Best0-100:$2.2fs",						.udsParamId={11,	11		}}, //0-100km/h Best Statistic /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="B100-200: $2.2fs",						.udsParamId={12,	12		}}, //0-100km/h Best Statistic /* @Shadin: Fit fixed-width fields on 18-character display. */
					{.name="DRIVE STYLE: $enum",					.udsParamId={15,	15		}}, //Drive Style
					{.name="RAM: $5.0fB",							.udsParamId={16,	16		}}, //Free RAM
				}
	};

	const char* dpfRegenEnumStrings[] = {
	    "NONE      ",
	    "DPF LO    ",
		"DPF HI    ",
		"NSC De-NOx",
		"NSC De-SOx",
		"SCR HeatUp",
		"NONE.     ",
		"?         "
	};

	const char* setbeltEnumStrings[] = {
	    "ON ",
	    "OFF",
		" ? "
	};

	const uint8_t gearArray[11]={'N','1','2','3','4','5','6','R','7','8','9'};

	const char* speedStatisticEnumStrings[] = {
		"MISSED ",
		"GO     ",
		"?      "
	};
#endif

