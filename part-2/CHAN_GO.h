/*
	CCPROG2 MP2 header file (.h source code)
    
    Do not forget to encode your name, section and date of submission.
    
    LASTNAME1, FIRSTNAME1:  CHAN, Enzo Rafael             SECTION1: 12A
    LASTNAME2, FIRSTNAME2:  GO, Aaron Daniel              SECTION2: 12A
    
    DATE SUBMITTED     : 3/22/24
		
	Rename this file using your last names in alphabetical order, for example CRUZ_TAN.h
		
	Make sure to include your header file in your C source code for MP Part 2.  
*/

/*
    Encode below this comment the following:
    
    1. #define directives
    2. typedef alias(es)for your string(s)
    3. declaration of your user-defined struct data type(s)
    4. typedef alias(es) for your struct data type(s)

    You may have as many typedef as you deem necessary.

    This header should NOT include the codes for any function definitions.  Function definitions
    should be encoded in your C source file only.
*/

/* You have to put an inline comment for each struct member as part of the documentation. */

#include <stdio.h>
#include <strings.h>

typedef char countryname[64];  // names of territories
typedef char global[7]; // simply for the string "global"

struct data_row {
    countryname name;
    double baseline_le;
    double airpollution_cle;
    double ambientpm_cle;
    double ozone_cle;
    double HAP_cle;
    double envi_occup_cle;
    double occup_cle;
    double unsafe_wash_cle;
    double metabolic_cle;
    double dietary_cle;
    double hi_glucose_cle;
    double tobacco_cle;
    double smoking_cle;
    double twohandsmoke_cle;
    double unsafe_sex_cle;
};

typedef struct data_row SoGADataRow;
