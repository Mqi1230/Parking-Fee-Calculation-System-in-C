#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
// delcare the functions
void convert_str_to_int(int, int); // user 
void calculateParkingCharges(int); // car park hour
void intCheck(int, int);

// create new data type (like int, double, float, char ...) 
struct car_info {
	char time_in_char[5];
	char time_out_char[5];
	long int time_in_int[2];
	long int time_out_int[2];
	double car_hour, charge;
}car[100];


int main() {
	//car_info car[100];
	int car_num = 0;
	int status;		//status = 1 is in, 2 is out
	
	printf("\n||         || |||||||| ||         ||||||   ||||   |||  ||| ||||||||\n");
	printf("||         || ||       ||       ||       ||    || || || || ||\n");
	printf("||   |||   || |||||||| ||       ||       ||    || ||    || ||||||||\n");
	printf(" || || || ||  ||       ||       ||       ||    || ||    || ||\n");
	printf("  |||   |||   |||||||| ||||||||   ||||||   ||||   ||    || ||||||||\n\n\n");
	
		
	printf("Please enter number of car(s):  ");
	scanf("%d", &car_num);
	if (car_num == EOF || car_num == 0) {
		printf("\nInvalid Input !!!");
		exit(0);
	}
	fflush(stdin); // clear input buffer
	printf("\nEnter time in format of 'HH:MM' only !!!\n");
	
	// for every every car (user input number of car above), user input the time of car enter and exit in STRING (array of char)
	for (int x=0; x<car_num; x++) {
		printf("Car %d:\n", x+1);
		printf("\tTime In\t:\t");
		status = 1;
		scanf("%s", &car[x].time_in_char);
		fflush(stdin);		// clear input buffer
		// car[0].time_in_char
		// car[1].time_in_char
		// car[2].time_in_char
		convert_str_to_int(x, status);
		
		printf("\tTime Out:\t");
		status = 2;
		scanf("%s", &car[x].time_out_char);
		fflush(stdin);
		
		//call convert_str_to_int to convert the time enter and exit to array of int.
		convert_str_to_int(x, status);
	}
	
	// affter enter all the car's enter and exit time, run this function to calculate the parking fee
	calculateParkingCharges(car_num);
}

/*
	function that check input of car time enter and exit (in char) is valid or not.
	i want the time format in HH:MM, so time[2] will be the ":", so this function check time[0], time[1], time[3], time[4] is a number or not
	while for time[2], it will skip
*/
void intCheck(int x, int status) {
	const char* ok = ":";
	switch (status) {
		case 1 : {
			for (int y=0; y<=4; y++) {
				if (y == 2){
					if (strchr(ok,car[x].time_in_char[y])) {
					continue;
					}
					else{
					printf("Invalid input!!!");
					exit(0);
					}
			}
				else if (isdigit(car[x].time_in_char[y]) == 0 ){
					printf("\nInvalid Input !!!");
					exit(0);
			}
		}
			break;
		}
		// Time in: 12:00
		// 0 1 2 3 4
		// 1 2 : 0 0
		// isdigit() -> 
		// char a -> 0
		// char 9 -> 1
		//char alpha = 'a'
		// int num = 8;
		// isdigit(num); -> 0
		// isdigit(alpha); -> 0 -> false
		//
		
		case 2 : {
			for (int y=0; y<=4; y++) {
				if (y == 2) {
					if (strchr(ok,car[x].time_out_char[y])) {
					continue;
					}
					else{
					printf("Invalid input!!!");
					exit(0);
					}
				}
				else if (isdigit(car[x].time_out_char[y]) == 0 ){
					printf("\nInvalid Input !!!");
					exit(0);
				}
		}
			break;
		}
		
		default : {
			break;
		}
	}
}


void convert_str_to_int(int x, int status) { // x = car number, status = in / out
	long int hour1, hour2, min1, min2;
	
	// run function intCheck to checck the format of time entered
	intCheck(x, status);
	
	// status 1 = time in, 2 = timeout
	// convert the time in char to int
	if (status == 1) {
		hour1 = car[x].time_in_char[0] - '0'; // hour1 = '2' - '0'->  int hour1 = 2
		hour2 = car[x].time_in_char[1] - '0'; // hour2 = '3'
		car[x].time_in_int[0] = hour1*10 + hour2; 
		
		hour1 = car[x].time_in_char[3] - '0';
		hour2 = car[x].time_in_char[4] - '0';
		car[x].time_in_int[1] = hour1*10 + hour2;

	} else if (status == 2) {
		hour1 = car[x].time_out_char[0] - '0';
		hour2 = car[x].time_out_char[1] - '0';
		car[x].time_out_int[0] = hour1*10 + hour2;
		
		hour1 = car[x].time_out_char[3] - '0';
		hour2 = car[x].time_out_char[4] - '0';
		car[x].time_out_int[1] = hour1*10 + hour2;
	}
	
	// checking for the time entered is available or not
	if (car[x].time_in_int[0]>23 || car[x].time_out_int[0]>23 || car[x].time_out_int[0]>59 || car[x].time_out_int[1]>59) {
		printf("\nInvalid Input !!!");
		exit(0);
	}
}

// calculate the parking fee
void calculateParkingCharges(int x) {
	long int minutes[x], hours_int;
	int y;
	double total_hour = 0, total_charge = 0;
	const double max_charge_hour = (15-5)/0.5 + 3;		// calculate the number of hour of max charge (RM 15)
	// first 3 hours -> rm 5
	// max charge RM 15
	// 3+ 20 -> rm 15
	// 23 -> rm 15
	printf("\n\n_________________________________________________");
	printf("\n|\t\t\t\t\t\t|\n|\tNum.\tHour(s)\t\tCharges(RM)\t|");
	for (y=0; y<x; y++) {
		minutes[y] = car[y].time_in_int[0]*60 + car[y].time_in_int[1];
		minutes[y+1] = car[y].time_out_int[0]*60 + car[y].time_out_int[1];
		// minutes[0] -> time in 750 min
		// minutes[1] -> time out 780 min
		car[y].car_hour = (double)(minutes[y+1]-minutes[y]) /60;
		
		if (car[y].car_hour < 0) {
			car[y].car_hour += 24;
		}
		
		if ((car[y].car_hour <= 3) && (car[y].car_hour > 0) ){
			car[y].charge = 5;
		} else if ((car[y].car_hour <= max_charge_hour) && (car[y].car_hour > 3)) {
			hours_int = car[y].car_hour;
			// double car[y].car_hour -> 5.5
			// int hours_int -> 5
			
			if (car[y].car_hour/hours_int > 1) {
				hours_int += 1; //  5 + 1 -> 6
				car[y].charge = 5 + (hours_int - 3)*0.5;
			} else {
				car[y].charge = 5 + (hours_int - 3)*0.5;
			}
		} else if (car[y].car_hour <= 24 && car[y].car_hour > 0 && car[y].car_hour >= max_charge_hour) {
			car[y].charge = 15;
		} 

		printf("\n|\t%d \t%.1lf \t\t%.2lf\t\t|", y+1, car[y].car_hour, car[y].charge);
		total_hour += car[y].car_hour;
		total_charge += car[y].charge;
	}
	
	printf("\n|\t\t\t\t\t\t|");
	printf("\n|\t\t\t\t\t\t|");
	printf("\n|===============================================|");
	printf("\n|\t\t\t\t\t\t|");
	printf("\n|  Total Hours\t: %.1lf\t\t\t\t|", total_hour);
	printf("\n|  Total Charges\t: RM %.2lf\t\t|", total_charge);
	printf("\n-------------------------------------------------");
}

