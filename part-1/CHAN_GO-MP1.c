/*
  CCPROG2 MP1 SOURCE CODE

    Do not forget to encode your name, section and date of submission.

    LASTNAME1, FIRSTNAME1: Chan, Enzo Rafael S.          SECTION1: 12A
    LASTNAME2, FIRSTNAME2: Go, Aaron Daniel              SECTION2: 12A

    DATE SUBMITTED     :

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
/* Do NOT include other header files. */ 

/*
  HARD REQUIREMENTS: NON-COMPLIANCE WILL MAKE YOUR SOLUTION INCORRECT or CAUSE POINT DEDUCTIONS!

  1. You must apply arrays and strings in MP Part 1 (MP1).
    2. Document your codes with SENSIBLE comments.
    3. Use double data type (not float) for all floating point 
       values/variables/functions/return type
    4. Do NOT use any global variables.
    5. Do NOT call printf() except inside the main() function.
    6. Do NOT use the following yet this MP.
        a. struct data type
      b. file processing functions such as fopen(), fclose(), etc.
  7. Do NOT use library functions that were NOT discussed in our class.
*/


/*
    You may declare any typedef that you need below this comment.
*/
typedef char countryname[64]; // names of territories
typedef char ordinalsuffix[3]; // ordinal numbers (1st, 2nd, 101st) in string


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
        Purpose: Swaps the values of doubles a and b to be used in the Selection Sort
        Parameters: Doubles a and b. Will be used on the Double data in the SoGA DATASET
        Return type: N/A (void function)
*/
void DoubleSwap(double *a, double *b) {
    double temp = *a;
    *a = *b;
    *b = temp;
}


/*
    Function 2:
        Purpose: Swaps values of two strings (countryname-s) a and b to be used in Selection Sort
        Parameters: countrynames a and b. Will be used on the countryname data in the SoGA DATASET
        Return type: N/A (void function)
*/
void TerritorySwap(countryname a, countryname b) {
    countryname temp;
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}


/*
    Function 3:
        Purpose: Will be used to convert a cardinal number (e.g. 1, 4, 100) to an ordinal number 
                 (e.g. 1st, 4th, 100th). The correct suffix of rank is placed in string place.
        Parameters: Rank n in int
        Return type: N/A
*/
void OrdinalConvert(int rank, char* rank_suffix) {
    if (rank % 100 == 11 || rank % 100 == 12 || rank % 100 == 13) {
        rank_suffix[0] = 't';
        rank_suffix[1] = 'h';
    } else if (rank % 10 == 1) {
        rank_suffix[0] = 's';
        rank_suffix[1] = 't';
    } else if (rank % 10 == 2) {
        rank_suffix[0] = 'n';
        rank_suffix[1] = 'd';
    } else if (rank % 10 == 3) {
        rank_suffix[0] = 'r';
        rank_suffix[1] = 'd';
    } else {
        rank_suffix[0] = 't';
        rank_suffix[1] = 'h';
    }
}


/*
    Function 4:
        Purpose: Answers Q1
        Parameters: Rank "n" in the question, and the arrays containing the list of territories and their respective baseline LE.
        Return type: Returns the index (int) of the territory (in the original territory array) with the nth highest baseline LE.

    Q1: What is the territory with the <insert parameter n>-th highest baseline life expectancy?
    A1: <Assume parameter = 100> Cabo_Verde
*/
int Q1_Answer(int rank, countryname* territories, double* baseline_le) {
    // Declare necessary variables
    countryname territories_copy[202];
    double baseline_le_copy[202]; // soon-to-be copies of arrays so that it will be sorted without affecting original array
  
    int i, j; // indices for loops
    int max; // max for selection sort
    int answer;

    // Copy the arrays via strcpy
    for (i = 0; i < 202; i++)
        strcpy(territories_copy[i], territories[i]);
    for (i = 0; i < 202; i++)
        baseline_le_copy[i] = baseline_le[i];

    // Apply modified selection sort
    //   - Only baseline_le_copy is used for comparison, but both arrays will go through swapping if needed
    //   - Sorts in reverse order from highest (index 0) to lowest (index 201)
    for (i = 0; i < 202; i++) {
        max = i;
        for (j = i + 1; j < 202; j++)
            if (baseline_le_copy[j] > baseline_le_copy[max])
                max = j;
        if (max != i) {
            DoubleSwap(&baseline_le_copy[i], &baseline_le_copy[max]);
            TerritorySwap(territories_copy[i], territories_copy[max]);
        }
    }

    // return values
    if (rank < 1 || rank > 202) // INVALID RANK NUMBER
        return -1;
    else
        // After the territories in territories_copy[] are sorted based on baseline le, we can simply find the 
        // index of territory in the original territories list via linear search
        for (i = 0; i < 202; i++)
            // compare territories[i] and the country with the nth highest baseline expectancy, territories_copy[n]
            if (strcmp(territories[i], territories_copy[rank - 1]) == 0)
                answer = i;
        return answer;
}


/*
    Function 5:
        Purpose: Answers Q2
        Parameters: Rank "n" in the question, and the arrays containing the list of territories and their respective losses
            in LE due to air pollution. The top n countries will be enumerated in array topterritories.
        Return type: [int] Return rank "n" if it is valid. Otherwise, returns -1.

    Q2: What are the top <insert parameter n> territories with the highest loss of life expectancy due to air pollution? [algorithm(s): selection sort]
    A2: <Assume parameter = 4> Solomon Islands, Papua New Guinea, Democratic People's Republic of Korea, Niger
*/
int Q2_Answer(int rank, countryname* territories, double* airpollution_cle, countryname* topterritories) {
    // Declare necessary variables
    countryname territories_copy[202];
    double airpollution_cle_copy[202]; // soon-to-be copies of arrays so that it will be sorted without affecting original array
    int i, j; // indices for loops
    int max; // max for selection sort

    // Copy the arrays via strcpy
    for (i = 0; i < 202; i++)
        strcpy(territories_copy[i], territories[i]);
    for (i = 0; i < 202; i++)
        airpollution_cle_copy[i] = airpollution_cle[i];

    // Apply modified selection sort
    //   - Only baseline_le_copy is used for comparison, but both arrays will go through swapping if needed
    //   - Sorts in reverse order from highest (index 0) to lowest (index 201)
    for (i = 0; i < 202; i++) {
        max = i;
        for (j = i + 1; j < 202; j++)
            if (airpollution_cle_copy[j] > airpollution_cle_copy[max])
                max = j;
        if (max != i) {
            DoubleSwap(&airpollution_cle_copy[i], &airpollution_cle_copy[max]);
            TerritorySwap(territories_copy[i], territories_copy[max]);
        }
    }


    // return values
    if (rank < 1 || rank > 202) // invalid rank
        return -1;
    else
        // After the territories in territories_copy[] are sorted based on change in LE due to air pollution, the top n
        // countries will be placed in array topterritories
        for (i = 0; i < rank; i++) {
            strcpy(topterritories[i], territories_copy[i]);
        }
        return rank;
}


/*
    Function 6:
        Purpose: Answers Q3
        Parameters: Array containing the losses due to unsafe sex
        Return type: [int] returns the index of the territory with the highest LE due to unsafe sex.

    Q3: What is the territory with the highest loss of life expectancy due to unsafe sex? [algorithm(s): maximum]
    A3: Lesotho
*/
int Q3_Answer(double* unsafe_sex_cle){
    int i;
    // maximum algorithm to find the highest value in the array
    double max = unsafe_sex_cle[0];
    for (i = 1; i < 202; i++) {
        if (unsafe_sex_cle[i] > max) {
            max = unsafe_sex_cle[i];
        }
    }
    //look for index of the highest value
    for (i = 0; i < 202; i++){
        if (unsafe_sex_cle[i] == max) {
            return i;
        }
    }
    return -1;
}


/*
    Function 7:
        Purpose: Answers Q4
        Parameters: Array containing the losses due to dietary factors
        Return type: [double] returns the average of the losses due to dietary factors

    Q4: What is the average loss of life expectancy due to dietary factors? [algorithm(s): average]
    A4: 1.746960784, rounded off to 1.75
*/
double Q4_Answer(double* dietary_cle) {
    //average algorithm
    int i;
    double sum = 0.0;
    for (i = 0; i < 202; i++) {
        sum += dietary_cle[i];
    }
    return sum / 202;
}



/*
    Function 8:
        Purpose: Answers Q5
        Parameters: Parameter1 in the question or the name of territory given, the arrays of the list of territories and their
            respective baseline LE. 
        Return type: 0 if territory given is valid. -1 if territory given is invalid.

    Q5: What is the baseline life expectancy of <insert parameter1> and what is <parameter1>’s rank among all 
        the territories in terms of baseline life expectancy with 1st being the highest?
    A2: <Assume parameter = 4> Solomon Islands, Papua New Guinea, Democratic People's Republic of Korea, Niger
*/
int Q5_Answer(countryname parameter1, countryname* territories, double* baseline_le, double* country_LE, int* rank) {

    // Declare necessary variables
    countryname territories_copy1[202]; // copy for territory binary search
    countryname territories_copy2[202]; // copy for finding baseline LE rank
    double baseline_le_copy[202]; // soon-to-be copies of arrays so that it will be sorted without affecting original array
    
    int i, j; // indices for loops
    int low, high, mid; int found = 0; // variables for binary search
    int min, max; // min, max for selection sort


    // Copy the arrays via strcpy
    for (i = 0; i < 202; i++) {
        strcpy(territories_copy1[i], territories[i]);
        strcpy(territories_copy2[i], territories[i]);
    }
    for (i = 0; i < 202; i++)
        baseline_le_copy[i] = baseline_le[i];


    // Apply first selection sort + binary search to determine if parameter1 is in territories array
    for (i = 0; i < 202; i++) {
        min = i;
        for (j = i + 1; j < 202; j++) 
            if (strcmp(territories_copy1[min], territories_copy1[j]) > 0) 
                 min = j;
        if (i != min)
            TerritorySwap(territories_copy1[min], territories_copy1[i]);
    }
    
    low = 0; high = 201;
    while (!found && low <= high) {
        mid = low + (high - low) / 2;
        if (strcmp(territories_copy1[mid], parameter1) == 0)
            found = 1;
        else if (strcmp(territories_copy1[mid], parameter1) > 0)
            high = mid - 1;
        else
            low = mid + 1;
    }
    if (!found) // value if not found is instantly -1.
        return -1;


    // If found, proceed to search for its rank among all territories in terms base LE via selection sort
    // Apply modified selection sort
    //   - Only baseline_le_copy is used for comparison, but both arrays will go through swapping if needed
    //   - Sorts in reverse order from highest (index 0) to lowest (index 201)
    for (i = 0; i < 202; i++) {
        max = i;
        for (j = i + 1; j < 202; j++)
            if (baseline_le_copy[j] > baseline_le_copy[max])
                max = j;
        if (max != i) {
            DoubleSwap(&baseline_le_copy[i], &baseline_le_copy[max]);
            TerritorySwap(territories_copy2[i], territories_copy2[max]);
        }
    }


    // Apply linear search to find parameter1 and its respective baseline LE value
    for (i = 0; i < 202; i++) {
        if (strcmp(parameter1, territories_copy2[i]) == 0) {
            *country_LE = baseline_le_copy[i];
            *rank = i;
            break;
        }
    }

    return 0;
}






int
main()
{
    /* Declare your own local variables. Describe the purpose of your local variables. */

    /* 
        Arrays of data from SoGA Excel file and txt file
    */
    // name of countries
    countryname territories[202];
    // baseline life expectancy (LE)
    double baseline_le[202];
    // change in LE due to different factors
    double airpollution_cle[202], ambientpm_cle[202], ozone_cle[202], HAP_cle[202], envi_occup_cle[202], occup_cle[202], unsafe_wash_cle[202], metabolic_cle[202], dietary_cle[202], hi_glucose_cle[202], tobacco_cle[202], smoking_cle[202], twohandsmoke_cle[202], unsafe_sex_cle[202];
    

    /*
        Function Parameters
    */
    // Q1 and Q2
    int rank, rank_copy; // Used in Q1 and Q2 for determining the top n or nth highest territory. rank_copy is essentially rank, but becomes -1 if rank is invalid.
    int territory_idx;   // Used in Q1 to determine the index of the correct territory in array territories[]
    countryname topterritories[202]; // Used in Q2 to enumerate the top n territories.
    // Q5
    countryname parameter1;
    double parameter1_le;
    ordinalsuffix suffix;

    // indices and other variables
    int i;
    int temp; // universal temporary variable



    /* Input Read for row Global (will not be used, and is scrapped by the next Input Read) */
    i = 0;
    scanf("%s %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf", territories[i], &baseline_le[i], 
        &airpollution_cle[i], &ambientpm_cle[i], &ozone_cle[i], &HAP_cle[i], &envi_occup_cle[i], 
        &occup_cle[i], &unsafe_wash_cle[i], &metabolic_cle[i], &dietary_cle[i], &hi_glucose_cle[i], 
        &tobacco_cle[i], &smoking_cle[i], &twohandsmoke_cle[i], &unsafe_sex_cle[i]);

    /* Input Read */
    for (i = 0; i < 202; i++) {
        scanf("%s %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf", territories[i], &baseline_le[i], 
            &airpollution_cle[i], &ambientpm_cle[i], &ozone_cle[i], &HAP_cle[i], &envi_occup_cle[i], 
            &occup_cle[i], &unsafe_wash_cle[i], &metabolic_cle[i], &dietary_cle[i], &hi_glucose_cle[i], 
            &tobacco_cle[i], &smoking_cle[i], &twohandsmoke_cle[i], &unsafe_sex_cle[i]);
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




    /* 
        QUESTION 1
    */
    printf("\nQUESTION 1 WILL HAVE 5 TEST CASES\n\n");

    // test case 1
    rank = 1;
    territory_idx = Q1_Answer(rank, territories, baseline_le);
    printf("Q1 What is the territory with the <insert parameter n>-th highest baseline life expectancy?\n");
    if (territory_idx != -1)
        printf("A1: <Assuming parameter n = %d> %s\n", rank, territories[territory_idx]);
    else
        printf("A1: <Assuming parameter n = %d> %s\n", rank, "INVALID RANK");
    printf("\n");

    // test case 2
    rank = 202;
    territory_idx = Q1_Answer(rank, territories, baseline_le);
    printf("Q1 What is the territory with the <insert parameter n>-th highest baseline life expectancy?\n");
    if (territory_idx != -1)
        printf("A1: <Assuming parameter n = %d> %s\n", rank, territories[territory_idx]);
    else
        printf("A1: <Assuming parameter n = %d> %s\n", rank, "INVALID RANK");
    printf("\n");

    // test case 3
    rank = 100;
    territory_idx = Q1_Answer(rank, territories, baseline_le);
    printf("Q1 What is the territory with the <insert parameter n>-th highest baseline life expectancy?\n");
    if (territory_idx != -1)
        printf("A1: <Assuming parameter n = %d> %s\n", rank, territories[territory_idx]);
    else
        printf("A1: <Assuming parameter n = %d> %s\n", rank, "INVALID RANK");
    printf("\n");

    // test case 4
    rank = 0;
    territory_idx = Q1_Answer(rank, territories, baseline_le);
    printf("Q1 What is the territory with the <insert parameter n>-th highest baseline life expectancy?\n");
    if (territory_idx != -1)
        printf("A1: <Assuming parameter n = %d> %s\n", rank, territories[territory_idx]);
    else
        printf("A1: <Assuming parameter n = %d> %s\n", rank, "INVALID RANK");
    printf("\n");

    // test case 5
    rank = 203;
    territory_idx = Q1_Answer(rank, territories, baseline_le);
    printf("Q1 What is the territory with the <insert parameter n>-th highest baseline life expectancy?\n");
    if (territory_idx != -1)
        printf("A1: <Assuming parameter n = %d> %s\n", rank, territories[territory_idx]);
    else
        printf("A1: <Assuming parameter n = %d> %s\n", rank, "INVALID RANK");
    printf("\n");





    /*
        QUESTION 2
    */
    printf("\n\nQUESTION 2 WILL HAVE 5 TEST CASES\n\n");

    // test case 1
    rank = 1;
    rank_copy = Q2_Answer(rank, territories, airpollution_cle, topterritories); // rank becomes -1 if invalid
    printf("Q2: What are the top <insert parameter n> territories with the highest loss of life expectancy due to air pollution?\n");
    if (rank_copy != -1) {
        printf("A2: <Assuming parameter n = %d>\n", rank);
        for (i = 0; i < rank; i++)
            printf("    %s\n", topterritories[i]);
        printf("\n");
    } else {
        printf("A2: <Assuming parameter n = %d> %s\n\n", rank, "INVALID RANK");
    }

    // test case 1
    rank = 202;
    rank_copy = Q2_Answer(rank, territories, airpollution_cle, topterritories); // rank becomes -1 if invalid
    printf("Q2: What are the top <insert parameter n> territories with the highest loss of life expectancy due to air pollution?\n");
    if (rank_copy != -1) {
        printf("A2: <Assuming parameter n = %d>\n", rank_copy);
        for (i = 0; i < rank; i++)
            printf("    %s\n", topterritories[i]);
        printf("\n");
    } else {
        printf("A2: <Assuming parameter n = %d> %s\n\n", rank, "INVALID RANK");
    }

    // test case 3
    rank = 0;
    rank_copy = Q2_Answer(rank, territories, airpollution_cle, topterritories); // rank becomes -1 if invalid
    printf("Q2: What are the top <insert parameter n> territories with the highest loss of life expectancy due to air pollution?\n");
    if (rank_copy != -1) {
        printf("A2: <Assuming parameter n = %d>\n", rank_copy);
        for (i = 0; i < rank; i++)
            printf("    %s\n", topterritories[i]);
        printf("\n");
    } else {
        printf("A2: <Assuming parameter n = %d> %s\n\n", rank, "INVALID RANK");
    }

    // test case 4
    rank = 203;
    rank_copy = Q2_Answer(rank, territories, airpollution_cle, topterritories); // rank becomes -1 if invalid
    printf("Q2: What are the top <insert parameter n> territories with the highest loss of life expectancy due to air pollution?\n");
    if (rank_copy != -1) {
        printf("A2: <Assuming parameter n = %d>\n", rank_copy);
        for (i = 0; i < rank; i++)
            printf("    %s\n", topterritories[i]);
        printf("\n");
    } else {
        printf("A2: <Assuming parameter n = %d> %s\n\n", rank, "INVALID RANK");
    }

    // test case 5
    rank = 4;
    rank_copy = Q2_Answer(rank, territories, airpollution_cle, topterritories); // rank becomes -1 if invalid
    printf("Q2: What are the top <insert parameter n> territories with the highest loss of life expectancy due to air pollution?\n");
    if (rank_copy != -1) {
        printf("A2: <Assuming parameter n = %d>\n", rank_copy);
        for (i = 0; i < rank; i++)
            printf("    %s\n", topterritories[i]);
        printf("\n");
    } else {
        printf("A2: <Assuming parameter n = %d> %s\n\n", rank, "INVALID RANK");
    }





    /*
        QUESTION 3
    */
    printf("\n\nQUESTION 3 IS A STRAIGHTFORWARD QUESTION W/ ONLY ONE TEST CASE\n\n");

    // test case 1
    printf("Q3: What is the territory with the highest loss of life expectancy due to unsafe sex?\n");
    int Q3 = Q3_Answer(unsafe_sex_cle);
    printf("A3: %s\n\n", territories[Q3]);




    /*
        QUESTION 4
    */
    printf("\n\nQUESTION 4 IS A STRAIGHTFORWARD QUESTION W/ ONLY ONE TEST CASE\n\n");

    // test case 1
    printf("Q4: What is the average loss of life expectancy due to dietary factors?\n");
    double Q4 = Q4_Answer(dietary_cle);
    printf("A4: %.2lf\n\n", Q4);




    /*
        QUESTION 5
    */
    printf("\n\nQUESTION 5 WILL HAVE 6 TEST CASES\n\n");

    // test case 1
    strcpy(parameter1, "Singapore");
    temp = Q5_Answer(parameter1, territories, baseline_le, &parameter1_le, &rank);
    printf("Q5: What is the baseline life expectancy of <insert parameter1> and what is <parameter1>’s rank among all the territories in terms of baseline life expectancy with 1st being the highest?\n");
    if (temp != -1) {
        OrdinalConvert(rank + 1, suffix);
        printf("A5: <Assuming parameter1 = %s> %.2lf %d%s\n", parameter1, parameter1_le, rank + 1, suffix);
    } else {
        printf("A5: <Assuming parameter1 = %s> INVALID PARAMETER", parameter1);
    }
    printf("\n");

    // test case 2
    strcpy(parameter1, "Japan");
    temp = Q5_Answer(parameter1, territories, baseline_le, &parameter1_le, &rank);
    printf("Q5: What is the baseline life expectancy of <insert parameter1> and what is <parameter1>’s rank among all the territories in terms of baseline life expectancy with 1st being the highest?\n");
    if (temp != -1) {
        OrdinalConvert(rank + 1, suffix);
        printf("A5: <Assuming parameter1 = %s> %.2lf %d%s\n", parameter1, parameter1_le, rank + 1, suffix);
    } else {
        printf("A5: <Assuming parameter1 = %s> INVALID PARAMETER", parameter1);
    }
    printf("\n");

    // test case 3
    strcpy(parameter1, "Iceland");
    temp = Q5_Answer(parameter1, territories, baseline_le, &parameter1_le, &rank);
    printf("Q5: What is the baseline life expectancy of <insert parameter1> and what is <parameter1>’s rank among all the territories in terms of baseline life expectancy with 1st being the highest?\n");
    if (temp != -1) {
        OrdinalConvert(rank + 1, suffix);
        printf("A5: <Assuming parameter1 = %s> %.2lf %d%s\n", parameter1, parameter1_le, rank + 1, suffix);
    } else {
        printf("A5: <Assuming parameter1 = %s> INVALID PARAMETER", parameter1);
    }
    printf("\n");

    // test case 4
    strcpy(parameter1, "Switzerland");
    temp = Q5_Answer(parameter1, territories, baseline_le, &parameter1_le, &rank);
    printf("Q5: What is the baseline life expectancy of <insert parameter1> and what is <parameter1>’s rank among all the territories in terms of baseline life expectancy with 1st being the highest?\n");
    if (temp != -1) {
        OrdinalConvert(rank + 1, suffix);
        printf("A5: <Assuming parameter1 = %s> %.2lf %d%s\n", parameter1, parameter1_le, rank + 1, suffix);
    } else {
        printf("A5: <Assuming parameter1 = %s> INVALID PARAMETER", parameter1);
    }
    printf("\n");

    // test case 5
    strcpy(parameter1, "North_Korea");
    temp = Q5_Answer(parameter1, territories, baseline_le, &parameter1_le, &rank);
    printf("Q5: What is the baseline life expectancy of <insert parameter1> and what is <parameter1>’s rank among all the territories in terms of baseline life expectancy with 1st being the highest?\n");
    if (temp != -1) {
        OrdinalConvert(rank + 1, suffix);
        printf("A5: <Assuming parameter1 = %s> %.2lf %d%s\n", parameter1, parameter1_le, rank + 1, suffix);
    } else {
        printf("A5: <Assuming parameter1 = %s> INVALID PARAMETER", parameter1);
    }
    printf("\n");

    // test case 6
    strcpy(parameter1, "Manila");
    temp = Q5_Answer(parameter1, territories, baseline_le, &parameter1_le, &rank);
    printf("Q5: What is the baseline life expectancy of <insert parameter1> and what is <parameter1>’s rank among all the territories in terms of baseline life expectancy with 1st being the highest?\n");
    if (temp != -1) {
        OrdinalConvert(rank + 1, suffix);
        printf("A5: <Assuming parameter1 = %s> %.2lf %d%s\n", parameter1, parameter1_le, rank + 1, suffix);
    } else {
        printf("A5: <Assuming parameter1 = %s> INVALID PARAMETER\n", parameter1);
    }
    printf("\n");

    return 0;
}
