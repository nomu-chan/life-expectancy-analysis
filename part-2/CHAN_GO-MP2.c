/*
	CCPROG2 MP2 SOURCE CODE

    Do not forget to encode your name, section and date of submission.
    
    LASTNAME1, FIRSTNAME1:  CHAN, Enzo Rafael             SECTION1: 12A
    LASTNAME2, FIRSTNAME2:  GO, Aaron Daniel              SECTION2: 12A
    
    DATE SUBMITTED     : 3/22/24
		
	Rename this file using your last names in alphabetical order, for example CRUZ_TAN.c
		
	Make sure to compile your C source code with a -Wall directive.  
	   Example: CCPROG2> gcc -Wall LASTNAME1_LASTNAME2.c
	   
	Fix all warnings.  Do NOT run the program if you still have a warning.  You must have
	0 error, 0 warning before running the program.
	   
	Run the resulting a.exe file in the command line with input and output (I/O) redirection.
	   Example: a < SoGA_DATASET.TXT > OUTPUT_LASTNAME1_LASTNAME2.TXT

*/

#include <stdio.h>
#include <string.h>

// include your own header file
#include "CHAN_GO.h"   

/* Do NOT include other header files. */ 

/* 
	HARD REQUIREMENTS: NON-COMPLIANCE WILL MAKE YOUR SOLUTION INCORRECT or CAUSE POINT DEDUCTIONS!
	
	1. You must apply struct data type in MP Part 2 (MP2).
       a. Declare a typedef in your header file (LASTNAME1_LASTNAME2.h) for a user-defined struct data type
          whose members will be used to store ONE row of SoGA data values.  This struct data type should NOT  
          have any array member except for the territory name (in other words, you have to specify 
          each risk factor as a structure member explicitly).      
       b. Use the typedef alias (that you declared in your header file) for a 1D array of struct to 
          represent and store ALL rows of the SoGA data values read from the SoGA_DATASET.txt file.
       c. Use the typedef alias as well to specify all struct or struct pointer 
          variables/pointers/parameters/function return type that you need in your function definitions.
       d. At least one function definition should use a dereference operator (denoted by an asterisk 
          symbol *) together with a structure member access operator (denoted by a dot symbol . ) 
          to access a structure member indirectly via a structure pointer variable.
       e. At least one other function definition should use a structure pointer operator (->) to 
          access a structure member indirectly via a structure pointer variable.
    2. Document your codes with SENSIBLE comments.
    3. Use double data type (not float) for all floating point values/variables/functions/return type.
    4. Do NOT use any global variables.
    5. Do NOT call printf() except inside the main() function.
    6. Do NOT use file processing functions such as fopen(), fclose(), etc.
	7. Do NOT use library functions that were NOT discussed in our class.
*/



/*
    ALL typedef declarations must be encoded in your header file.  
    All #define must be encoded in your header file.
    Do NOT place them in this file.
*/

   
/*
    Define any function that you need below this comment.  

    The following should be included as comments and appear BEFORE EACH function definition:
       a. Purpose: describe succintly what the function is supposed to accomplish.
       b. Parameters: describe succintly the nature/purpose of each parameter.
       c. Return type: if the function is not void, describe succintly what it will return as a result.          

    For functions that serve as answers to the questions, include the following as comments
    BEFORE the function definition itself:
       a. Question number, and the actual question.
       b. Thereafter, type the answer number, and the corresponding expected answer.
    
    For example: 
      Q1:  Which country has the lowest baseline life expectancy?
      A1:  Lesotho

    Document the body of the function by including comments alongside codes that you think
    may not be easy to understand to the person reading the codes. 
*/

/*
   Function 1:
      Purpose: Put scanned values data from scanf into a struct
      Parameters: *info which is the struct that will be inputted info into
                  a is row data with string data type (territory or "Global")
                  b, c, ..., h, l, m, ..., s are row data with double data type
      Return type: N/A
*/
void input_data(SoGADataRow *info, countryname a, double b, double c, double d, double e, double f, double g, double h, double l, double m, double o, double p, double q, double r, double s, double t) {
   strcpy((*info).name, a);
   (*info).baseline_le = b;
   (*info).airpollution_cle = c;
   (*info).ambientpm_cle = d;
   (*info).ozone_cle = e;
   (*info).HAP_cle = f;
   (*info).envi_occup_cle = g;
   (*info).occup_cle = h;
   (*info).unsafe_wash_cle = l;
   (*info).metabolic_cle = m;
   (*info).dietary_cle = o;
   (*info).hi_glucose_cle = p;
   (*info).tobacco_cle = q;
   (*info).smoking_cle = r;
   (*info).twohandsmoke_cle = s;
   (*info).unsafe_sex_cle = t;
}

/*
   Function 2:
      Purpose: Swaps the values of structs of Row Info a and b to be used in the Selection Sort
      Parameters: pointers of structs of Row Info a and b
      Return type: N/A (void function)
*/
void SoGARowSwap(SoGADataRow *a, SoGADataRow *b) {
    SoGADataRow temp = *a;
    *a = *b;
    *b = temp;
}

/*
   Function 3:
      Purpose: Answers Q1 via Maximum Algorithm
      Parameters: Array of structs containing Row Info of all territories, and the number of territories
            The answer territpory is stored in result.
      Return type: (DOUBLE) The territory's corresponding reduction in LE due to high plasma glucose.

   Q1: Which territory has the highest reduction in life expectancy due to high fasting plasma glucose? 
         Display the name of the territory and the corresponding life expectancy.
   A1: Fiji: 5.54
*/
double Q1_Answer(SoGADataRow *territories_info, int num_territories, countryname result) {

   // VARIABLE DECLARATION
   int i, max_idx = 0;
   double max;
   
   // Maximum Algorithm
   for (i = 1; i < num_territories; i++)
      if ((*(territories_info + i)).hi_glucose_cle > (*(territories_info + max_idx)).hi_glucose_cle)
         max_idx = i;//go through every territory and find the highest glucose value

   max = (*(territories_info + max_idx)).hi_glucose_cle;

   // Answers Needed
   strcpy(result, (*(territories_info + max_idx)).name);
   return max;
}

/*
   Function 4:
      Purpose: Answers Q2
      Parameters: Array of structs containing Row Info of all territories, and the number of territories
      Return type: (DOUBLE) Returns the average loss of life expectancy due to unsafe sex
      
   Q2: What is the average loss of life expectancy due to unsafe sex? [algorithm(s): Average]
   A2: 0.54
*/
double Q2_Answer(SoGADataRow *territories_info, int num_territories) {
    int i;
    double sum = 0;
    for (i = 0; i < num_territories; i++){
        sum += (territories_info + i)->unsafe_sex_cle;
    }
    return sum / num_territories;
}

/*
  Function 5:
      Purpose: Answers Q3
      Parameters: 
      Return type: Returns if param is valid (1) or invalid (0)

   Q3: Which are the top <parameter_number> territories with the highest baseline life expectancy? List the names of the territories 
      with the corresponding life expectancy starting from the highest to the lowest.
   A3 [Note, Parameter used is 3]: 
    Singapore: 84.57
    Japan: 84.56
    Iceland: 83.89

*/
int Q3_Answer(SoGADataRow *territories_info, SoGADataRow *answer_q3_list, int num_territories, int param){

   // VARIABLE DECLARATION
   SoGADataRow territories_info_copy[num_territories]; // make a copy of the array of structs of territories & their info
   int i, j, max; // general indices, and variables used in selection sort

   // Copying Process
   for (i = 0; i < num_territories; i++)
      territories_info_copy[i] = territories_info[i];

   // Selection Sort
   for (i = 0; i < num_territories - 1; i++) {
      max = i;
      for (j = i + 1; j < num_territories; j++)
         if (territories_info_copy[max].baseline_le < territories_info_copy[j].baseline_le)
            max = j;

      if (max != i)
         SoGARowSwap(&territories_info_copy[max], &territories_info_copy[i]);
   }

   // Place top <parameter_number> territory structs in answer_q3_list
   for (i = 0; i < param; i++)
      answer_q3_list[i] = territories_info_copy[i];

   // Check validity
   if (param <= 0 || param > num_territories)
      return 0;
   else
      return 1;

}

/*
  Function 6:
      Purpose: Answers Q4
      Parameters: Array of structs containing Row Info of all territories, the number of territories, and param number
      Returns: count of the number of territories with a higher value than the parameter.

   Q4: How many territories have at least <parameter_number> year/s of life expectancy reduction due to high fasting plasma glucose? [algorithm(s): Count]
   A4 [Note: Parameter used is 2]: 77
*/
int Q4_Answer(SoGADataRow *territories_info, int num_territories, double n){
   int i, ctr = 0;
   for (i = 0; i < num_territories; i++){
      if (territories_info[i].hi_glucose_cle >= n)
         ctr++;
   }
   return ctr;
}

/*
  Function 7:
      Purpose: Answers Q5
      Parameters: 
      Return type: 1 if found, 0 if not found

   Q5: What are the reductions in life expectancy due to pollution, tobacco, smoking, and secondhand smoking for <parameter_name>? 
      Display the values in the respective other. [algorithm(s): Binary Search after sorting]
   A5 [Note: Parameter used is China]: 
   Pollution: 1.85
   Tobacco: 2.78
   Smoking: 2.44
   Secondhand Smoking: 0.39
*/
int Q5_Answer(SoGADataRow *territories_info, SoGADataRow *answer_q5, int num_territories, countryname param){

   // VARIABLE DECLARATION
   SoGADataRow territories_info_copy[256]; // make a copy of the array of structs of territories & their info
   int i, j, min, low, high, mid, found; // general indices, and variables used in selection sort & binary search

   // Copying Process
   for (i = 0; i < num_territories; i++)
      territories_info_copy[i] = territories_info[i];

   // Selection Sort
   for (i = 0; i < num_territories - 1; i++) {
      min = i;
      for (j = i + 1; j < num_territories; j++)
         if (strcmp(territories_info_copy[j].name, territories_info_copy[min].name) < 0)
            min = j;

      if (min != i)
         SoGARowSwap(&territories_info_copy[min], &territories_info_copy[i]);
   }

   // Binary Search
   low = 0; high = num_territories - 1;
   found = 0;
   while (!found && low <= high) {
      mid = low + (high - low) / 2;
      if (strcmp(territories_info_copy[mid].name, param) == 0)
         found = 1;
      else if (strcmp(territories_info_copy[mid].name, param) > 0)
         high = mid - 1;
      else
         low = mid + 1;
   }

   // Obtain results.
   if (found) {
      *answer_q5 = territories_info_copy[mid];
      return 1;
   } else
      return 0;

}

int
main()
{
    /* Declare your own local variables. Describe the purpose of your local variables. */

   SoGADataRow all_info[256];          // array of structs that store all rows in the dataset
   SoGADataRow territories_info[256];  // array of structs that store all TERRITORIES and their data
   SoGADataRow global_info;            // struct that store GLOBAL data

   // OTHER INDICES and TEMPORARY VARAIBLES
   int i, j; // general index/indices variable/s
   int n, nStart = 1; // nStart will be used for scanf while loop, n is the number of data scanned
   int num_territories = 0, global = 0; // number of territories, and if a global row exists
   countryname a; double b, c, d, e, f, g, h, l, m, o, p, q, r, s, t; // will be used as temporary variables for scanf

   // VARIABLES FOR EACH QUESTION
   // Q1
   double answer_q1_cle;               // answer to Q1, stored in two different variables
   countryname answer_q1_territory;    // one for the territory, and the other for its respective change in LE due to high fasting plasma glucose.
   // Q2
   double answer_q2;                   // answer to Q2
   // Q3
   int param3[5];                      // array consisting of the five parameters used in Q3
   int param3_valid;                   // determines if param3 is a valid parameter
   SoGADataRow answer_q3_list[256];    // answer to Q3: array of structs containing the territories with the highest baseline LE.
   // Q4
   double param4[3];                   // array consisting of the three parameters used in Q4
   int answer_q4;                      // answer to Q4
   // Q5
   countryname param5[3];              // array consisting of the three parameters used in Q5
   int param5_valid;                   // determines if param5 is a valid parameter
   SoGADataRow answer_q5;              // if param5 is valid, this contains the answers to Q5

    
   // INPUT THE SoGA_DATASET via input redirection
   // All data goes in all_info. Additionally, territorial data goes in territories_info, and global data goes in global_info
   while (nStart) {
      n = scanf("%s %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf", a, &b, &c, &d, &e, &f, &g, &h, &l, &m, &o, &p, &q, &r, &s, &t);
      if (n != 16) {
         nStart = 0;
      } else {
         if (strcmp(a, "Global") == 0) {
            input_data(&all_info[num_territories + global], a, b, c, d, e, f, g, h, l, m, o, p, q, r, s, t);
            input_data(&global_info, a, b, c, d, e, f, g, h, l, m, o, p, q, r, s, t);
            global++;
         } else {
            input_data(&all_info[num_territories + global], a, b, c, d, e, f, g, h, l, m, o, p, q, r, s, t);
            input_data(&territories_info[num_territories], a, b, c, d, e, f, g, h, l, m, o, p, q, r, s, t);
            num_territories++;
         }
      }
   }
   
    /* 
       Call the function that answers a question. Thereafter, use printf() to print the question 
       and the corresponding answer.  For example:

       expectancy = Q1_Answer(territory, param_x, param_y); // where expectancy, territory, param_x and param_y are local variables.

       printf("Q1: Which territory has the lowest baseline life expectancy?\n");
       printf("A1: %s %lf\n", territory, expectancy);       

       TEST CASES HARD REQUIREMENTS:
       You should have multiple test cases, i.e., functions calls to answer those 
       Questions that involve parameter(s).  There should be function calls with
       different actual paramete values.  For questions that require searching
       (linear or binary search), there should be a test case, i.e., a  function 
       call with a search key parameter that does not exist, i.e., NOT FOUND scenario.
    */

   printf("\n");

   /*
      Question 1
   */
   answer_q1_cle = Q1_Answer(territories_info, num_territories, answer_q1_territory);
   printf("Q1: Which territory has the highest reduction in life expectancy due to high fasting plasma glucose? \nDisplay the name of the territory and the corresponding life expectancy.\n");
   printf("A1: %s: %.6lf\n", answer_q1_territory, answer_q1_cle);
   printf("\n");

   /*
      Question 2
   */
   answer_q2 = Q2_Answer(territories_info, num_territories);
   printf("Q2: What is the average loss of life expectancy due to unsafe sex?\n");
   printf("A2: %.6lf\n", answer_q2);
   printf("\n");

   /*
      Question 3
   */
   printf("Note: Q3 will have three (5) test cases\n");
   param3[0] = 3; param3[1] = 0; param3[2] = 1; param3[3] = num_territories; param3[4] = num_territories + 1;
   printf("Q3: Which are the top <parameter_number> territories with the highest baseline life expectancy?\nList the names of the territories with the corresponding life expectancy starting from the highest to the lowest.\n");
   for (i = 0; i < 5; i++) {
      param3_valid = Q3_Answer(territories_info, answer_q3_list, num_territories, param3[i]);
      printf("A3: [Note, Parameter used is %d]\n", param3[i]);
      if (param3_valid)
         for (j = 0; j < param3[i]; j++)
            printf("\t%s: %.6lf\n", answer_q3_list[j].name, answer_q3_list[j].baseline_le);
      else
         printf("\tINVALID PARAMETER\n");
   }
   printf("\n");

   /*
      Question 4
   */
   param4[0] = 2; param4[1] = 4.5; param4[2] = 6;
   printf("Note: Q4 will have three (3) test cases\n");
   printf("Q4: How many territories have at least <parameter_number> year/s of life expectancy reduction due to high fasting plasma glucose?\n");
   for (i = 0; i < 3; i++) {
      answer_q4 = Q4_Answer(territories_info, num_territories, param4[i]);
      printf("A4: [Note: Parameter used is %.2lf] %d\n", param4[i], answer_q4);
   }
   printf("\n");

   /*
      Question 5
   */
   strcpy(param5[0], "China"); strcpy(param5[1], "Philippines"); strcpy(param5[2], "Manila");
   printf("Note: Q5 will have three (3) test cases\n");
   printf("Q5: What are the reductions in life expectancy due to pollution, tobacco, smoking, and secondhand smoking for <parameter_name>?\nDisplay the values in the respective other.\n");
   for (i = 0; i < 3; i++) {
      param5_valid = Q5_Answer(territories_info, &answer_q5, num_territories, param5[i]);
      printf("A5: [Note: Parameter used is %s]: \n", param5[i]);
      if (param5_valid)
         printf("\tPollution: %.6lf\n\tTobacco: %.6lf\n\tSmoking: %.6lf\n\tSecondhand Smoking: %.6lf\n", answer_q5.airpollution_cle, answer_q5.tobacco_cle, answer_q5.smoking_cle, answer_q5.twohandsmoke_cle);
      else
         printf("\tINVALID PARAMETER\n");
   }
   printf("\n");

	return 0;
}



