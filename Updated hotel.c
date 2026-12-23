#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>

// FUNCTION DECLARE
int CHOICESCAN(); // FOR YES/NO CHOICES
int ROOMSCAN(); // FOR SELECTING ROOM TYPE 1-3
int DATEVALID(int month,int day,int year);
int NUMSCAN();
int PACKAGESCAN();
int VALIDPHONE(char phone[]);
void Clearmoto();

struct ROOM { // .ROOMTYPE
    // SELECTING ROOM TYPEa
    char roomName[30]; // .ROOMTYPE.roomName
    float roomPrice; // .ROOMTYPE.roomPrice
    int roomNumber; // .ROOMTYPE. roomNumber
    float totalRoomPrice; // .ROOMTYPE.totalRoomPrice
    // CHECKING FOR DATE AVAILABILITY
    int datesReserved[2][12][31]; // .ROOMTYPE.datesReserved[][][]
    int daysStay; // .ROOMTYPE.datesStay
    // ASK ADDITIONAL PACKAGE
    char addPackage[9][30]; // .ROOMTYPE.addPackage[]
    float packagePrice[9];
    float totalPackagePrice; // .ROOMTYPE.totalPackagePrice
};

struct CUSTINFO { // .CUSTOMERINFO
    // CUSTOMER INFORMATION
    char custName[50]; // .CUSTOMERINFO.custName
    char phone[12]; // .CUSTOMERINFO.phone
    char discountEligible[50]; // .CUSTOMERINFO.discountEligible
};

struct ROOMDETAILS {

    // ROOM DETAILS
    struct ROOM ROOMTYPE;
    // CUSTOMER INFORMATION
    struct CUSTINFO CUSTOMERINFO;
    // BILLING
    float discount; // .discount
    float totalReservationFee; // .totalReservationFee
};

void SearchTakenRoomsByDate(struct ROOMDETAILS STANDARD[], struct ROOMDETAILS DELUXE[], struct ROOMDETAILS SUITE[]);
void EditReservation(struct ROOMDETAILS STANDARD[], struct ROOMDETAILS DELUXE[], struct ROOMDETAILS SUITE[]);
void PrintReservationFile(char path[]);
struct ROOMDETAILS *FindRoomByNumber(struct ROOMDETAILS STANDARD[], struct ROOMDETAILS DELUXE[], struct ROOMDETAILS SUITE[], int room_num);

int MENUSCAN();
int FindReservationFile(char reservationNumber[], char foundPath[]);
void DeleteReservation(struct ROOMDETAILS STANDARD[], struct ROOMDETAILS DELUXE[], struct ROOMDETAILS SUITE[]);

int isRoomAvailable(struct ROOMDETAILS *room, int year, int month, int day, int DaysStay);
void ReserveRoom(struct ROOMDETAILS *room, int year, int month, int day, int DaysStay);
void CancelReservation(struct ROOMDETAILS *room, int year, int month, int day, int DaysStay);

// MAIN

int main()
	{
		// VARIABLES DECLARE
	    int loop = 0;
	    int roomChoice;
	    int year;
	    int month;
	    int day;
	    int DaysStay;

	    // STRUCT DECLARE
	    struct ROOMDETAILS STANDARD[5] = {0};
	    struct ROOMDETAILS DELUXE[3] = {0};
	    struct ROOMDETAILS SUITE[2] = {0};

	    // INITIALIZES VALUES FOR STANDARD ROOMS SUCH AS NAME,PRICE,AND ROOM NUMBERS
	    for(int i = 0; i < 5; i++){
	        // ROOM NAME
	        strcpy(STANDARD[i].ROOMTYPE.roomName, "Standard Room");
	        // ROOM PRICE
	        STANDARD[i].ROOMTYPE.roomPrice = 1500.00;
	        // ROOM NUMBER
	        STANDARD[i].ROOMTYPE.roomNumber = 101 + i; // 100 because 1 = first floor
	    }

	    // INITIALIZES VALUES FOR DELUXE ROOMS SUCH AS NAME,PRICE,AND ROOM NUMBERS
	    for(int i = 0; i < 3; i++){
	        // ROOM NAME
	        strcpy(DELUXE[i].ROOMTYPE.roomName, "Deluxe Room");
	        // ROOM PRICE
	        DELUXE[i].ROOMTYPE.roomPrice = 3000.00;
	        // ROOM NUMBER
	        DELUXE[i].ROOMTYPE.roomNumber = 201 + i; // 200 because 2 = second floor
	    }

	    // INITIALIZES VALUES FOR SUITE ROOMS SUCH AS NAME,PRICE,AND ROOM NUMBERS
	    for(int i = 0; i < 2; i++){
	        // ROOM NAME
	        strcpy(SUITE[i].ROOMTYPE.roomName, "Suite Room");
	        // ROOM PRICE
	        SUITE[i].ROOMTYPE.roomPrice = 5000.00;
	        // ROOM NUMBER
	        SUITE[i].ROOMTYPE.roomNumber = 301 + i; // 300 because 3 = third floor
	    }

	    // DIRECTORIES
		DIR *folder;
		struct dirent *data;

		folder = opendir("Reservations");

		if (folder == NULL) {
			printf ("Error opening file!\n");
	        return 1;
		}
	    // READS ALL .txt FILES INSIDE THE FOLDER
	    while ((data = readdir(folder)) != NULL) {

		if (strstr(data->d_name, ".txt")) {
    		char path[50];

    		// CREATES FILE PATH
    		sprintf (path, "Reservations/%s", data->d_name);

			FILE *fp = fopen (path, "r");
			if (fp == NULL){
                continue;
            }

			char line[50];

			int room_num, month_read, day_read, year_read, stay_read;

			// SCAN EACH LINE OF TEXT FILE
			while (fgets(line, sizeof(line), fp)) {
				// EXTRACT DATE
			    if (sscanf(line, "Date\t\t\t:   %02d-%02d-%02d", &month_read, &day_read, &year_read) == 3) {
			    }
			    // EXTRACT ROOM NO.
			    if (sscanf(line, "Room Number\t\t:   %d", &room_num) == 1) {
			    }
				// EXTRACT NO. DAYS RESERVED
			    if (sscanf(line, "Days\t\t\t:   %d", &stay_read) == 1) {
			    }
			}

    		fclose (fp);

    		// VALIDATE ROOM AVAILABILITY
    		struct ROOMDETAILS *check = NULL;

    		for (int i = 0; i < 5; i++) {
    			if (STANDARD[i].ROOMTYPE.roomNumber == room_num) {
    				check = &STANDARD[i];
				}
			}

			for (int i = 0; i < 3; i++) {
    			if (DELUXE[i].ROOMTYPE.roomNumber == room_num) {
    				check = &DELUXE[i];
				}
			}

			for (int i = 0; i < 2; i++) {
    			if (SUITE[i].ROOMTYPE.roomNumber == room_num) {
    				check = &SUITE[i];
				}
			}

			// RESTORE RESERVED DATES FROM TEXT FILES
			if (check != NULL) {
				ReserveRoom(check, year_read, month_read, day_read, stay_read);
			}
		}
	}

	closedir(folder);

    // MAIN CODE

do {
		printf("======================================================\n");
		printf("|                HOTEL ROOM RESERVATION              |\n");
		printf("======================================================\n");
		printf("[1] Make a Reservation\n");
		printf("[2] Search Taken Rooms by Date\n");
		printf("[3] Edit a Reservation\n");
		printf("[4] Delete a Reservation\n");
		printf("[5] Exit\n");
		printf("Please select a number: ");

		int menuChoice = MENUSCAN();

		if (menuChoice == 2) {
		    SearchTakenRoomsByDate(STANDARD, DELUXE, SUITE);
		    loop = 1;
		    continue;
		}

		if (menuChoice == 3) {
		    EditReservation(STANDARD, DELUXE, SUITE);
		    loop = 1;
		    continue;
		}

		if (menuChoice == 4) {
		    DeleteReservation(STANDARD, DELUXE, SUITE);
		    loop = 1;
		    continue;
		}

		if (menuChoice == 5) {
		    break;
		}



	// ---------------------- RESERVATION DATE ----------------------

	do {
    printf("\nPlease enter reservation date (MM DD YY): ");
    while(scanf("%d %d %d", &month, &day, &year) != 3) {
    	printf("\nInvalid input: Please enter numbers only (MM DD YY): ");
    	while (getchar () != '\n');
    	continue;
	}

    if (!DATEVALID(month, day, year)) {
        printf("\nInvalid Input: Please try again.");
    }
	} while (!DATEVALID(month, day, year));

	printf("\nHow many days will you be staying?: ");
	DaysStay = NUMSCAN();

        // ---------------------- ROOM TYPE ----------------------

        printf ("\n=================== ROOM TYPES ===================\n");
		printf ("[1] Standard Room (Good for 2)\t-   PHP 1500.00/day\n");
		printf ("[2] Deluxe Room (Good for 3)\t-   PHP 3000.00/day\n");
		printf ("[3] Suite Room	(Good for 5)\t-   PHP 5000.00/day\n");

		printf ("\nChoose room type: ");
		roomChoice = ROOMSCAN();

        struct ROOMDETAILS *CHOSEN = NULL; // pointer to chosen room

        switch (roomChoice) {
            case 1: { // Standard
                for (int i = 0; i < 5; i++) {
                    if (isRoomAvailable(&STANDARD[i], year, month, day, DaysStay)) {
                        CHOSEN = &STANDARD[i];
                        break;
                    }
                }
                if (CHOSEN == NULL) {
                    printf("\nSorry, no Standard rooms are available for those dates.\n");
                }
                break;
            }

            case 2: { // Deluxe
                for (int i = 0; i < 3; i++) {
                    if (isRoomAvailable(&DELUXE[i], year, month, day, DaysStay)) {
                        CHOSEN = &DELUXE[i];
                        break;
                }
                    }
                if (CHOSEN == NULL) {
                    printf("\nSorry, no Deluxe rooms are available for those dates.\n");
                }
                break;
            }

            case 3: { // Suite
                for (int i = 0; i < 2; i++) {
                    if (isRoomAvailable(&SUITE[i], year, month, day, DaysStay)) {
                        CHOSEN = &SUITE[i];
                        break;
                    }
                }
                if (CHOSEN == NULL) {
                    printf("\nSorry, no Suite rooms are available for those dates.\n");
                }
                break;
            }
        }

        // ---------------------- RESERVE DATE ----------------------
        if (CHOSEN == NULL) {
            printf("- All rooms of this type are already booked for those dates.\n\n");
            loop = 1;
            continue;
        }

        if (CHOSEN != NULL) {
            ReserveRoom(CHOSEN, year, month, day, DaysStay);
            printf("- Room %d is available\n", CHOSEN->ROOMTYPE.roomNumber);
        }

        // ---------------------- PACKAGES ----------------------

        for (int i = 0; i < 9; i++) {
            CHOSEN->ROOMTYPE.addPackage[i][0] = '\0';
            CHOSEN->ROOMTYPE.packagePrice[i] = 0;
        }

        printf ("\n=============== AVAILABLE PACKAGES ===============\n");
		printf ("[0] No Additional Package\t-   PHP 0.00\n");
		printf ("[1] Breakfast Package\t\t-   PHP 500.00/day\n");
		printf ("[2] Premium Dining Package\t-   PHP 1600.00/day\n");
		printf ("[3] All-in Family Package\t-   PHP 1200.00\n");
		printf ("[4] Honeymoon Package\t\t-   PHP 2500.00\n");
		printf ("[5] Business Package\t\t-   PHP 1500.00\n");
		printf ("[6] Spa & Wellness Package\t-   PHP 1800.00\n");
		printf ("[7] Birthday Package\t\t-   PHP 1300.00\n");
		printf ("[8] Swimming Pool Package\t-   PHP 600.00\n");
		printf ("[9] Gym & Fitness Package\t-   PHP 700.00\n\n");

		CHOSEN->ROOMTYPE.totalPackagePrice = 0;  //--------------------------New added
		CHOSEN->discount = 0;					//--------------------------New added //Resets the pckge price and discunts

		for(int j = 0; j < 9; j++){
            int end = 0;
            printf ("==================================================\n");
            printf ("Select Additional Packages: ");
            int packChoice = PACKAGESCAN();

            switch (packChoice) {
                case 0:
                    end = 1;
                    break;
                case 1:
                    strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Breakfast Package");
                    CHOSEN->ROOMTYPE.packagePrice[j] = (500 * DaysStay);
                    CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                    printf("You Selected: Breakfast Package\t\t-   PHP 500.00/day\n");
                    break;
                case 2:
                    strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Premium Dining Package");
                    CHOSEN->ROOMTYPE.packagePrice[j] = (1600 * DaysStay);
                    CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                    printf("You Selected: Premium Dining Package\t-   PHP 1600.00/day\n");
                    break;
                case 3:
                    strcpy(CHOSEN->ROOMTYPE.addPackage[j], "All-in Family Package");
                    CHOSEN->ROOMTYPE.packagePrice[j] = 1200;
                    CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                    printf("You Selected: All-in Family Package\t-   PHP 1200.00\n");
                    break;
                case 4:
                    strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Honeymoon Package");
                    CHOSEN->ROOMTYPE.packagePrice[j] = 2500;
                    CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                    printf("You Selected: Honeymoon Package\t\t-   PHP 2500.00\n");
                    break;
                case 5:
                    strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Business Package");
                    CHOSEN->ROOMTYPE.packagePrice[j] = 1500;
                    CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                    printf("You Selected: Business Package\t\t-   PHP 1500.00\n");
                    break;
                case 6:
                    strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Spa & Wellness Package");
                    CHOSEN->ROOMTYPE.packagePrice[j] = 1800;
                    CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                    printf("You Selected: Spa & Wellness Package\t-   PHP 1800.00\n");
                    break;
                case 7:
                    strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Birthday Package");
                    CHOSEN->ROOMTYPE.packagePrice[j] = 1300;
                    CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                    printf("You Selected: Birthday Package\t\t-   PHP 1300.00\n");
                    break;
                case 8:
                    strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Swimming Pool Package");
                    CHOSEN->ROOMTYPE.packagePrice[j] = 600;
                    CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                    printf("You Selected: Swimming Pool Package\t-   PHP 600.00\n");
                    break;
                case 9:
                    strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Gym & Fitness Package");
                    CHOSEN->ROOMTYPE.packagePrice[j] = 700;
                    CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                    printf("You Selected: Gym & Fitness Package\t-   PHP 700.00\n");
                    break;
            }

            if(end == 1){
                break;
            }

		}

        // ---------------------- FEE COMPUTATION ----------------------
        CHOSEN->ROOMTYPE.daysStay = DaysStay;
        CHOSEN->ROOMTYPE.totalRoomPrice = CHOSEN->ROOMTYPE.roomPrice * CHOSEN->ROOMTYPE.daysStay;
        CHOSEN->totalReservationFee = CHOSEN->ROOMTYPE.totalRoomPrice + CHOSEN->ROOMTYPE.totalPackagePrice;

        // ---------------------- CUSTOMER INFORMATION ----------------------

		printf ("\n============== CUSTOMER INFORMATION ==============\n");
        printf("To proceed with your reservation, Please enter the following information:");
        // NAME
        printf("\n- Please enter your Name: ");
        scanf(" %[^\n]", CHOSEN->CUSTOMERINFO.custName);

        // CONTACT NUMBER

        do{
            printf("- Please enter your contact number: ");
            scanf(" %[^\n]", CHOSEN->CUSTOMERINFO.phone);

            if(!VALIDPHONE(CHOSEN->CUSTOMERINFO.phone)){
                printf("Invalid phone number.\n");
            }

        } while(!VALIDPHONE(CHOSEN->CUSTOMERINFO.phone));

        // ---------------------- DISCOUNT VALIDITY ----------------------

        printf ("\n==================== DISCOUNT ====================\n");

        printf("Are you eligible for certain discounts (PWD or SENIOR)?");
        printf("\n[1] Yes ");
        printf("\n[2] No ");
        printf("\nPlease Select a number: ");

        strcpy(CHOSEN->CUSTOMERINFO.discountEligible, "N/A");
        int choice = CHOICESCAN();

        if(choice == 1){
            printf("\nWhat discount are you eligible for? ");
            printf("\n[1] PWD Discount ");
            printf("\n[2] Senior Citizen Discount ");
            printf("\nPlease Select a number: ");

            int choice2 = CHOICESCAN();

            CHOSEN->discount = CHOSEN->totalReservationFee * 0.2;

            if(choice2 == 1){
                strcpy(CHOSEN->CUSTOMERINFO.discountEligible, "PWD Discount (20%)");
            }
            if(choice2 == 2){
                strcpy(CHOSEN->CUSTOMERINFO.discountEligible, "SENIOR CITIZEN Discount (20%)");
            }
        }

        // ---------------------------------------- OUTPUT -----------------------------------------

		printf("\n========       HOTEL CUSTOMER RECEIPT      =======\n");

		printf("CUSTOMER DETAILS\n");
        printf("Name\t\t\t:   %s\n", CHOSEN->CUSTOMERINFO.custName);
        printf("Phone\t\t\t:   %s\n", CHOSEN->CUSTOMERINFO.phone);
        printf("Date\t\t\t:   %02d-%02d-%02d\n",month,day,year);

        printf("\nROOM DETAILS\n");
        printf("Room\t\t\t:   %s\n", CHOSEN->ROOMTYPE.roomName);
        printf("Room Number\t\t:   %d\n", CHOSEN->ROOMTYPE.roomNumber);
        printf("Days\t\t\t:   %d\n", CHOSEN->ROOMTYPE.daysStay);
        printf("Room Fee\t\t:   PHP %.2f\n", CHOSEN->ROOMTYPE.totalRoomPrice);

		printf("\nPACKAGE DETAILS\n");
        for (int j = 0; j < 9; j++) {
            if (CHOSEN->ROOMTYPE.addPackage[j][0] != '\0') {
                printf("-%s\t:   PHP %.2f\n", CHOSEN->ROOMTYPE.addPackage[j], CHOSEN->ROOMTYPE.packagePrice[j]);
            }
        }
        printf("Package Fee\t\t:   PHP %.2f\n\n", CHOSEN->ROOMTYPE.totalPackagePrice);

		printf("TOTAL\t\t\t:   PHP %.2f\n", CHOSEN->totalReservationFee);
        printf("Discount\t\t:   %s\n", CHOSEN->CUSTOMERINFO.discountEligible);
        printf("Discount Deduction\t:   PHP %.2f\n", CHOSEN->discount);

        printf("\nOUTSTANDING BALANCE\t:   PHP %.2f\n", CHOSEN->totalReservationFee - CHOSEN->discount);

        // ---------------------- File printing ----------------------

        int proceed;

        printf("\nProceed with the Reservation?");
        printf("\n[1] Yes");
        printf("\n[2] No");
        printf("\nPlease enter a number: ");
        proceed = CHOICESCAN();

        if(proceed == 2){
            CancelReservation(CHOSEN, year, month, day, DaysStay);
        }
        if(proceed == 1){

    char reservationNumber[30];
	char filename[100];
													//---------------All 4 New Added
	sprintf(reservationNumber, "%d%02d%02d%d", CHOSEN->ROOMTYPE.roomNumber, month, day, year);
	sprintf(filename, "Reservations/%s_%s.txt", reservationNumber, CHOSEN->CUSTOMERINFO.custName);

            FILE *fp = fopen(filename, "w");
            if (fp == NULL){
                printf("Error opening file!\n");
                continue;
            }
            fprintf(fp, "======== ONII-CHAN'S HOTEL CUSTOMER RECEIPT =======\n");

			fprintf(fp, "CUSTOMER DETAILS\n");
            fprintf(fp, "Name\t\t\t:   %s\n", CHOSEN->CUSTOMERINFO.custName);
            fprintf(fp, "Phone\t\t\t:   %s\n", CHOSEN->CUSTOMERINFO.phone);
            fprintf(fp, "Date\t\t\t:   %02d-%02d-%02d\n",month,day,year);

			fprintf(fp, "\nROOM DETAILS\n");
            fprintf(fp, "Room\t\t\t:   %s\n", CHOSEN->ROOMTYPE.roomName);
            fprintf(fp, "Room Number\t\t:   %d\n", CHOSEN->ROOMTYPE.roomNumber);
            fprintf(fp, "Days\t\t\t:   %d\n", CHOSEN->ROOMTYPE.daysStay);
            fprintf(fp, "Room Fee\t\t:   PHP %.2f\n", CHOSEN->ROOMTYPE.totalRoomPrice);

            fprintf(fp, "\nPACKAGE DETAILS\n");
            for (int j = 0; j < 9; j++) {
                if (CHOSEN->ROOMTYPE.addPackage[j][0] != '\0') {
                    fprintf(fp, "-%s\t:   PHP %.2f\n", CHOSEN->ROOMTYPE.addPackage[j], CHOSEN->ROOMTYPE.packagePrice[j]);
                }
            }
            fprintf(fp, "Package Fee\t\t:   PHP %.2f\n\n", CHOSEN->ROOMTYPE.totalPackagePrice);

			fprintf(fp, "TOTAL\t\t\t:   PHP %.2f\n", CHOSEN->totalReservationFee);
            fprintf(fp, "Discount\t\t:   %s\n", CHOSEN->CUSTOMERINFO.discountEligible);
            fprintf(fp, "Discount Deduction\t:   PHP %.2f\n", CHOSEN->discount);

            fprintf(fp, "\nOUTSTANDING BALANCE\t:   PHP %.2f\n", CHOSEN->totalReservationFee - CHOSEN->discount);

            fclose(fp);
            printf("\nReservation Number: %s\n", reservationNumber);
			printf("Receipt saved as %s_%s.txt\n", reservationNumber, CHOSEN->CUSTOMERINFO.custName);

        }

        // ---------------------- FOR PROGRAM LOOPING ----------------------

        loop = 1;
		printf("\n");		//------------------replaced by this para balik sa menu;

    } while (loop == 1);

    printf("\nThank you!");

    return 0;
}


int CHOICESCAN(){
    int num;
    while( (scanf("%d", &num)) != 1 || (num < 1) || num > 2 ){
        printf("\nInvalid input: Please enter a Valid Number");
        printf("\nPlease re-enter your input: ");
        while(getchar() != '\n'); // Clear buffer
    }

    return num;
}

int ROOMSCAN(){
    int num;
    while( (scanf("%d", &num)) != 1 || num < 1 || num > 3 ){
        printf("\nInvalid input: Please enter a Valid Number", num);
        printf("\nPlease re-enter your input: ");
        while(getchar() != '\n'); // Clear buffer
    }
    return num;
}

int NUMSCAN(){
    int num;
    while( (scanf("%d", &num)) != 1 || (num < 1) ){
        printf("\nInvalid input: Please enter a Valid Number", num);
        printf("\nPlease re-enter your input: ");
        while(getchar() != '\n'); // Clear buffer
    }

    return num;
}

int DATEVALID(int month,int day,int year){

    if (year > 27){
        return 0;
    }
    if (year < 26){
        return 0;
    }

    int month_days[12] = {31,28,31,30,31,30,31,31,30,31,30,31};

    if(month < 1 || month > 12){
        return 0;
    }

    if (day < 1 || day > month_days[month - 1]){
        return 0;
    }
        return 1;
}

int isRoomAvailable(struct ROOMDETAILS *room, int year, int month, int day, int DaysStay) {
    int month_days[12] = {31,28,31,30,31,30,31,31,30,31,30,31};

    // Map year to index (2026 -> 0, 2027 -> 1)
    int yIndex = (year == 26) ? 0 : 1;
    int mIndex = month - 1; // 0-based
    int dIndex = day - 1;   // 0-based

    for (int stay = 0; stay < DaysStay; stay++) {
        // Check if already reserved
        if (room->ROOMTYPE.datesReserved[yIndex][mIndex][dIndex] == 1) {
            return 0; // not available
        }

        // Advance to next day
        dIndex++;
        if (dIndex >= month_days[mIndex]) {
            dIndex = 0;
            mIndex++;
            if (mIndex >= 12) {
                mIndex = 0;
                yIndex++;
                if (yIndex > 1) {
                    return 0; // beyond 2027
                }
            }
        }
    }

    return 1; // available
}

void ReserveRoom(struct ROOMDETAILS *room, int year, int month, int day, int DaysStay) {
    int month_days[12] = {31,28,31,30,31,30,31,31,30,31,30,31};

    // Map year to index (2026 -> 0, 2027 -> 1)
    int yIndex = (year == 26) ? 0 : 1;
    int mIndex = month - 1; // 0-based
    int dIndex = day - 1;   // 0-based

    for (int stay = 0; stay < DaysStay; stay++) {
        // Reserve room for that day
        room->ROOMTYPE.datesReserved[yIndex][mIndex][dIndex] = 1;

        // Advance to next day
        dIndex++;
        if (dIndex >= month_days[mIndex]) {
            dIndex = 0;
            mIndex++;
            if (mIndex >= 12) {
                mIndex = 0;
                yIndex++;
            }
        }
    }
}

int PACKAGESCAN(){
    int num;
    while( (scanf("%d", &num)) != 1 || num < 0 || num > 9 ){
        printf("\nInvalid input: Please enter a Valid Number", num);
        printf("\nPlease re-enter your input: ");
        while(getchar() != '\n'); // Clear buffer
    }
    return num;
}

int VALIDPHONE(char phone[]){

    // CHECK IF 11 DIGITS
    if(strlen(phone) != 11){
        return 0;
    }

    // START WITH 09 (PH NUMBER)
    if(phone[0] != '0' || phone[1] != '9'){
        return 0;
    }

    // CHECK IF ALL DIGITS
    for(int i = 0; i < 11; i++){
        if(!isdigit(phone[i])){
            return 0;
        }
    }

    return 1;
}

void CancelReservation(struct ROOMDETAILS *room, int year, int month, int day, int DaysStay) {
    int month_days[12] = {31,28,31,30,31,30,31,31,30,31,30,31};

    // Map year to index (2026 -> 0, 2027 -> 1)
    int yIndex = (year == 26) ? 0 : 1;
    int mIndex = month - 1; // 0-based
    int dIndex = day - 1;   // 0-based

    for (int stay = 0; stay < DaysStay; stay++) {
        // Reserve room for that day
        room->ROOMTYPE.datesReserved[yIndex][mIndex][dIndex] = 0;

        // Advance to next day
        dIndex++;
        if (dIndex >= month_days[mIndex]) {
            dIndex = 0;
            mIndex++;
            if (mIndex >= 12) {
                mIndex = 0;
                yIndex++;
            }
        }
    }
}

int MENUSCAN() {
    int num;

    while ((scanf("%d", &num)) != 1 || num < 1 || num > 5) {
        printf("\nInvalid input: Please enter a valid number");
        printf("\nPlease re-enter your input: ");
        while (getchar() != '\n');
    }

    return num;
}

int FindReservationFile(char reservationNumber[], char foundPath[]) {
    DIR *folder;
    struct dirent *data;

    folder = opendir("Reservations");

    if (folder == NULL) {
        printf("Error opening Reservations folder!\n");
        return 0;
    }

    int codeLength = strlen(reservationNumber);

    while ((data = readdir(folder)) != NULL) {
        if (strstr(data->d_name, ".txt")) {
            if (strncmp(data->d_name, reservationNumber, codeLength) == 0) {
                if (data->d_name[codeLength] == '_' || data->d_name[codeLength] == '.') {
                    sprintf(foundPath, "Reservations/%s", data->d_name);
                    closedir(folder);
                    return 1;
                }
            }
        }
    }

    closedir(folder);
    return 0;
}

void DeleteReservation(struct ROOMDETAILS STANDARD[], struct ROOMDETAILS DELUXE[], struct ROOMDETAILS SUITE[]) {
    char reservationNumber[30];
    char path[100];
    char line[150];

    int room_num = 0;
    int month_read = 0;
    int day_read = 0;
    int year_read = 0;
    int stay_read = 0;

    printf("\nEnter Reservation Number to Delete: ");
    scanf(" %s", reservationNumber);
	Clearmoto();

    if (!FindReservationFile(reservationNumber, path)) {
        printf("\nReservation not found.\n\n");
        return;
    }

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        printf("\nError opening reservation file.\n\n");
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "Date: %d-%d-%d", &month_read, &day_read, &year_read);
        sscanf(line, "Days: %d", &stay_read);
        sscanf(line, "Room Number: %d", &room_num);
    }

    fclose(fp);

    struct ROOMDETAILS *deleteRoom = NULL;

    for (int i = 0; i < 5; i++) {
        if (STANDARD[i].ROOMTYPE.roomNumber == room_num) {
            deleteRoom = &STANDARD[i];
        }
    }

    for (int i = 0; i < 3; i++) {
        if (DELUXE[i].ROOMTYPE.roomNumber == room_num) {
            deleteRoom = &DELUXE[i];
        }
    }

    for (int i = 0; i < 2; i++) {
        if (SUITE[i].ROOMTYPE.roomNumber == room_num) {
            deleteRoom = &SUITE[i];
        }
    }

    if (deleteRoom != NULL) {
        CancelReservation(deleteRoom, year_read, month_read, day_read, stay_read);
    }

    if (remove(path) == 0) {
        printf("\nReservation deleted successfully.\n\n");
    } else {
        printf("\nError deleting reservation.\n\n");
    }
}


void SearchTakenRoomsByDate(struct ROOMDETAILS STANDARD[], struct ROOMDETAILS DELUXE[], struct ROOMDETAILS SUITE[]) {
    int month, day, year;

    do {
        printf("\nEnter date to search taken rooms (MM DD YY): ");
        while (scanf("%d %d %d", &month, &day, &year)!= 3) {
        	printf("\nInvalid date! Please numbers only (MM DD YY): ");
        while (getchar () != '\n');
		}

        if (!DATEVALID(month, day, year)) {
            printf("\nInvalid date. Please try again.\n");
        }
    } while (!DATEVALID(month, day, year));

    int yIndex = (year == 26) ? 0 : 1;
    int mIndex = month - 1;
    int dIndex = day - 1;

    int found = 0;

    printf("\nTaken rooms on %02d-%02d-%02d:\n", month, day, year);

    for (int i = 0; i < 5; i++) {
        if (STANDARD[i].ROOMTYPE.datesReserved[yIndex][mIndex][dIndex] == 1) {
            printf("- Room %d: Standard Room\n", STANDARD[i].ROOMTYPE.roomNumber);
            found = 1;
        }
    }

    for (int i = 0; i < 3; i++) {
        if (DELUXE[i].ROOMTYPE.datesReserved[yIndex][mIndex][dIndex] == 1) {
            printf("- Room %d: Deluxe Room\n", DELUXE[i].ROOMTYPE.roomNumber);
            found = 1;
        }
    }

    for (int i = 0; i < 2; i++) {
        if (SUITE[i].ROOMTYPE.datesReserved[yIndex][mIndex][dIndex] == 1) {
            printf("- Room %d: Suite Room\n", SUITE[i].ROOMTYPE.roomNumber);
            found = 1;
        }
    }

    if (!found) {
        printf("- No rooms are taken on this date.\n");
    }

    printf("\n");
}

void PrintReservationFile(char path[]) {
    FILE *fp = fopen(path, "r");
    char line[150];

    if (fp == NULL) {
        printf("\nError opening reservation file.\n");
        return;

    }

    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }

    fclose(fp);
	}

void EditReservation(struct ROOMDETAILS STANDARD[], struct ROOMDETAILS DELUXE[], struct ROOMDETAILS SUITE[]) {
	char reservationNumber[30];
	char oldPath[100];
	char line[150];

	char custName[50] = "";
	char phone [12] = "";
	char discountEligible[50] = "N/A";

	int old_room_num = 0;
	int old_month = 0, old_day = 0, old_year = 0, old_days = 0;

	printf("\nEnter Reservaton Number to Edit: ");
	scanf(" %s", reservationNumber);
	Clearmoto();

	if (!FindReservationFile(reservationNumber, oldPath)) {
		printf("\nReservation not found.\n\n");
		return;
	}

	printf("\nCurrent Reservation:\n\n");
	PrintReservationFile(oldPath);

	FILE *fp = fopen(oldPath, "r");

	if (fp == NULL) {
		printf("\nError opening reservation file.\n\n");
		return;
	}

	while (fgets(line, sizeof(line), fp)) {
		sscanf(line, "Name\t\t\t:   %[^\n]", custName);
		sscanf(line, "Phone\t\t\t:   %s", phone);
        sscanf(line, "Date\t\t\t:   %d-%d-%d", &old_month, &old_day, &old_year);
        sscanf(line, "Room Number\t\t:   %d", &old_room_num);
        sscanf(line, "Days\t\t\t:   %d", &old_days);
        sscanf(line, "Discount\t\t:   %[^\n]", discountEligible);
	}

	fclose(fp);

	struct ROOMDETAILS *oldRoom = FindRoomByNumber(STANDARD, DELUXE, SUITE, old_room_num);

	if (oldRoom != NULL) {
		CancelReservation(oldRoom, old_year, old_month, old_day, old_days);

	}

	int month, day, year, DaysStay;
	int roomChoice;
	struct ROOMDETAILS *CHOSEN = NULL;

	do {
	    printf("\nEnter new reservation date (MM DD YY): ");
	    while (scanf("%d %d %d", &month, &day, &year) != 3) {
	    	printf("\nInvalid date! Please enter numbers only (MM DD YY): ");
	    while (getchar () != '\n');
		}

	    if (!DATEVALID(month, day, year)) {
	        printf("\nInvalid date. Please try again.");
	    }
	} while (!DATEVALID(month, day, year));

    printf("\nHow many days will you be staying?: ");
    DaysStay = NUMSCAN();

    printf ("\n=================== ROOM TYPES ===================\n");
    printf ("[1] Standard Room (Good for 2)\t-   PHP 1500.00/day\n");
    printf ("[2] Deluxe Room (Good for 3)\t-   PHP 3000.00/day\n");
    printf ("[3] Suite Room	(Good for 5)\t-   PHP 5000.00/day\n");

    printf ("\nChoose new room type: ");
    roomChoice = ROOMSCAN();

    switch (roomChoice) {
    case 1:
        for (int i = 0; i < 5; i++) {
            if (isRoomAvailable(&STANDARD[i], year, month, day, DaysStay)) {
                CHOSEN = &STANDARD[i];
                break;
            }
        }
        break;

    case 2:
        for (int i = 0; i < 3; i++) {
            if (isRoomAvailable(&DELUXE[i], year, month, day, DaysStay)) {
                CHOSEN = &DELUXE[i];
                break;
            }
        }
        break;

    case 3:
        for (int i = 0; i < 2; i++) {
            if (isRoomAvailable(&SUITE[i], year, month, day, DaysStay)) {
                CHOSEN = &SUITE[i];
                break;
            }
        }
        break;
	}

	if (CHOSEN == NULL) {
	    printf("\nNo available room for the new selected details. Edit cancelled.\n");

	    if (oldRoom != NULL) {
	        ReserveRoom(oldRoom, old_year, old_month, old_day, old_days);
	    }

	    return;
	}

	if (CHOSEN != NULL) {
            ReserveRoom(CHOSEN, year, month, day, DaysStay);
            printf("- Room %d is available\n", CHOSEN->ROOMTYPE.roomNumber);
    }

	ReserveRoom(CHOSEN, year, month, day, DaysStay);

	strcpy(CHOSEN->CUSTOMERINFO.custName, custName);
	strcpy(CHOSEN->CUSTOMERINFO.phone, phone);
	strcpy(CHOSEN->CUSTOMERINFO.discountEligible, discountEligible);

	CHOSEN->ROOMTYPE.daysStay = DaysStay;
	CHOSEN->ROOMTYPE.totalRoomPrice = CHOSEN->ROOMTYPE.roomPrice * DaysStay;
	CHOSEN->ROOMTYPE.totalPackagePrice = 0;
	CHOSEN->discount = 0;

	for (int i = 0; i < 9; i++) {
	    CHOSEN->ROOMTYPE.addPackage[i][0] = '\0';
	    CHOSEN->ROOMTYPE.packagePrice[i] = 0;
	}

    printf ("\n=============== AVAILABLE PACKAGES ===============\n");
	printf ("[0] No Additional Package\t-   PHP 0.00\n");
	printf ("[1] Breakfast Package\t\t-   PHP 500.00/day\n");
	printf ("[2] Premium Dining Package\t-   PHP 1600.00/day\n");
	printf ("[3] All-in Family Package\t-   PHP 1200.00\n");
	printf ("[4] Honeymoon Package\t\t-   PHP 2500.00\n");
	printf ("[5] Business Package\t\t-   PHP 1500.00\n");
	printf ("[6] Spa & Wellness Package\t-   PHP 1800.00\n");
	printf ("[7] Birthday Package\t\t-   PHP 1300.00\n");
	printf ("[8] Swimming Pool Package\t-   PHP 600.00\n");
	printf ("[9] Gym & Fitness Package\t-   PHP 700.00\n\n");

    for (int j = 0; j < 9; j++) {
        int end = 0;
		printf ("==================================================\n");
        printf ("Select Additional Packages: ");
        int packChoice = PACKAGESCAN();

	    switch (packChoice) {
	        case 0:
	            end = 1;
	            break;
	        case 1:
                strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Breakfast Package");
                CHOSEN->ROOMTYPE.packagePrice[j] = (500 * DaysStay);
                CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                printf("You Selected: Breakfast Package\t\t-   PHP 500.00/day\n");
                break;
            case 2:
                strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Premium Dining Package");
                CHOSEN->ROOMTYPE.packagePrice[j] = (1600 * DaysStay);
                CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                printf("You Selected: Premium Dining Package\t-   PHP 1600.00/day\n");
                break;
            case 3:
                strcpy(CHOSEN->ROOMTYPE.addPackage[j], "All-in Family Package");
                CHOSEN->ROOMTYPE.packagePrice[j] = 1200;
                CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                printf("You Selected: All-in Family Package\t-   PHP 1200.00\n");
                break;
            case 4:
                strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Honeymoon Package");
                CHOSEN->ROOMTYPE.packagePrice[j] = 2500;
                CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                printf("You Selected: Honeymoon Package\t\t-   PHP 2500.00\n");
                break;
            case 5:
                strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Business Package");
                CHOSEN->ROOMTYPE.packagePrice[j] = 1500;
                CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                printf("You Selected: Business Package\t\t-   PHP 1500.00\n");
                break;
            case 6:
                strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Spa & Wellness Package");
                CHOSEN->ROOMTYPE.packagePrice[j] = 1800;
                CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                printf("You Selected: Spa & Wellness Package\t-   PHP 1800.00\n");
                break;
            case 7:
                strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Birthday Package");
                CHOSEN->ROOMTYPE.packagePrice[j] = 1300;
                CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                printf("You Selected: Birthday Package\t\t-   PHP 1300.00\n");
                break;
            case 8:
                strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Swimming Pool Package");
                CHOSEN->ROOMTYPE.packagePrice[j] = 600;
                CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                printf("You Selected: Swimming Pool Package\t-   PHP 600.00\n");
                break;
            case 9:
                strcpy(CHOSEN->ROOMTYPE.addPackage[j], "Gym & Fitness Package");
                CHOSEN->ROOMTYPE.packagePrice[j] = 700;
                CHOSEN->ROOMTYPE.totalPackagePrice += CHOSEN->ROOMTYPE.packagePrice[j];
                printf("You Selected: Gym & Fitness Package\t-   PHP 700.00\n");
                break;
	    }

	    if (end == 1) {
	        break;
	    }
	}

    CHOSEN->totalReservationFee = CHOSEN->ROOMTYPE.totalRoomPrice + CHOSEN->ROOMTYPE.totalPackagePrice;

    if (strcmp(CHOSEN->CUSTOMERINFO.discountEligible, "N/A") != 0) {
        CHOSEN->discount = CHOSEN->totalReservationFee * 0.2;
    }

    printf("\n======== ONII-CHAN'S HOTEL CUSTOMER RECEIPT =======\n");

	printf("CUSTOMER DETAILS\n");
    printf("Name\t\t\t:   %s\n", CHOSEN->CUSTOMERINFO.custName);
    printf("Phone\t\t\t:   %s\n", CHOSEN->CUSTOMERINFO.phone);
    printf("Date\t\t\t:   %02d-%02d-%02d\n",month,day,year);

    printf("\nROOM DETAILS\n");
    printf("Room\t\t\t:   %s\n", CHOSEN->ROOMTYPE.roomName);
    printf("Room Number\t\t:   %d\n", CHOSEN->ROOMTYPE.roomNumber);
    printf("Days\t\t\t:   %d\n", CHOSEN->ROOMTYPE.daysStay);
    printf("Room Fee\t\t:   PHP %.2f\n", CHOSEN->ROOMTYPE.totalRoomPrice);

	printf("\nPACKAGE DETAILS\n");
    for (int j = 0; j < 9; j++) {
        if (CHOSEN->ROOMTYPE.addPackage[j][0] != '\0') {
            printf("-%s\t:   PHP %.2f\n", CHOSEN->ROOMTYPE.addPackage[j], CHOSEN->ROOMTYPE.packagePrice[j]);
        }
    }
    printf("Package Fee\t\t:   PHP %.2f\n\n", CHOSEN->ROOMTYPE.totalPackagePrice);

	printf("TOTAL\t\t\t:   PHP %.2f\n", CHOSEN->totalReservationFee);
    printf("Discount\t\t:   %s\n", CHOSEN->CUSTOMERINFO.discountEligible);
    printf("Discount Deduction\t:   PHP %.2f\n", CHOSEN->discount);

    printf("\nOUTSTANDING BALANCE\t:   PHP %.2f\n", CHOSEN->totalReservationFee - CHOSEN->discount);

    char newReservationNumber[30];
    char newPath[100];

    sprintf(newReservationNumber, "%d%02d%02d%d", CHOSEN->ROOMTYPE.roomNumber, month, day, year);
    sprintf(newPath, "Reservations/%s_%s.txt", newReservationNumber, CHOSEN->CUSTOMERINFO.custName);

    fp = fopen(newPath, "w");

    if (fp == NULL) {
        printf("\nError saving edited reservation.\n");
        return;
    }

    fprintf(fp, "======== ONII-CHAN'S HOTEL CUSTOMER RECEIPT =======\n");

	fprintf(fp, "CUSTOMER DETAILS\n");
    fprintf(fp, "Name\t\t\t:   %s\n", CHOSEN->CUSTOMERINFO.custName);
    fprintf(fp, "Phone\t\t\t:   %s\n", CHOSEN->CUSTOMERINFO.phone);
    fprintf(fp, "Date\t\t\t:   %02d-%02d-%02d\n",month,day,year);

	fprintf(fp, "\nROOM DETAILS\n");
    fprintf(fp, "Room\t\t\t:   %s\n", CHOSEN->ROOMTYPE.roomName);
    fprintf(fp, "Room Number\t\t:   %d\n", CHOSEN->ROOMTYPE.roomNumber);
    fprintf(fp, "Days\t\t\t:   %d\n", CHOSEN->ROOMTYPE.daysStay);
    fprintf(fp, "Room Fee\t\t:   PHP %.2f\n", CHOSEN->ROOMTYPE.totalRoomPrice);

    fprintf(fp, "\nPACKAGE DETAILS\n");
    for (int j = 0; j < 9; j++) {
        if (CHOSEN->ROOMTYPE.addPackage[j][0] != '\0') {
            fprintf(fp, "-%s\t:   PHP %.2f\n", CHOSEN->ROOMTYPE.addPackage[j], CHOSEN->ROOMTYPE.packagePrice[j]);
        }
    }
    fprintf(fp, "Package Fee\t\t:   PHP %.2f\n\n", CHOSEN->ROOMTYPE.totalPackagePrice);

	fprintf(fp, "TOTAL\t\t\t:   PHP %.2f\n", CHOSEN->totalReservationFee);
    fprintf(fp, "Discount\t\t:   %s\n", CHOSEN->CUSTOMERINFO.discountEligible);
    fprintf(fp, "Discount Deduction\t:   PHP %.2f\n", CHOSEN->discount);

    fprintf(fp, "\nOUTSTANDING BALANCE\t:   PHP %.2f\n", CHOSEN->totalReservationFee - CHOSEN->discount);

    fclose(fp);

    remove(oldPath);

    printf("\nReservation edited successfully!\n");
	printf("New Reservation Number: %s\n", newReservationNumber);
	printf("New Receipt saved as %s_%s.txt\n\n", newReservationNumber, CHOSEN->CUSTOMERINFO.custName);
}


struct ROOMDETAILS *FindRoomByNumber(struct ROOMDETAILS STANDARD[], struct ROOMDETAILS DELUXE[], struct ROOMDETAILS SUITE[], int room_num) {
    for (int i = 0; i < 5; i++) {
        if (STANDARD[i].ROOMTYPE.roomNumber == room_num) {
            return &STANDARD[i];
        }
    }

    for (int i = 0; i < 3; i++) {
        if (DELUXE[i].ROOMTYPE.roomNumber == room_num) {
            return &DELUXE[i];
        }
    }

    for (int i = 0; i < 2; i++) {
        if (SUITE[i].ROOMTYPE.roomNumber == room_num) {
            return &SUITE[i];
        }
    }

    return NULL;

}

void Clearmoto() {
	    while (getchar() != '\n');
	}
