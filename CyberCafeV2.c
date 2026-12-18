#include <stdio.h>
#include <stdlib.h>
#include<time.h>


//<---------------------------Constants----------------------------------------->
#define MAX_CUSTOMERS 200
#define TOTAL_PCS     10
#define GAMING_START  8        /* PCs 8,9,10 are gaming PCs */
#define NORMAL_RATE   100.0f   /* Rs per hour */
#define GAMING_RATE   200.0f   /* Rs per hour */


/* ---------------- Data structure ---------------- */
typedef struct {
    int    id;
    char   name[50]; //size of characters in customers name upto 49 last one will be '\0'
    int    pcNo;
    time_t loginTime;
    time_t logoutTime;
    int    minutes;     /* total minutes used (after checkout) */
    float  bill;        /* total bill (after checkout) */
    int    active;      /* 1 = still using PC, 0 = checked out */
} Customer; //Customer is a datatype AND customers is an array of Customer structures.


/* All customers are kept in this array while the program runs */
//Customer=Struct datatype,customers=Array name ,[MAX_CUSTOMERS]=[200](this statment combines array with structure it means that here we declared an array of size 200 which can store 200 customers structures(id,name etc))
Customer customers[MAX_CUSTOMERS]; 
int count = 0;




// <-------------------------------Function prototypes--------------------------->
void clearScreen(void);
void clearbuffer();
void waitForEnter();
int readInt(const char *prompt, int min, int max);
float getRate(int pcNo);
int isPcFree(int pcNo) ;
void checkIn(void);
void CustomerName( char *ptrName);
void checkOut(void);
int findById(id);
void printReceipt(Customer c);
void  formatTime(time_t t, char *buf);


// <-------------------Function Definitions---------------------------------------->

void clearScreen(void) //To Clear prevoius output
{
  system("cls");
}

void clearbuffer() //to clear buffer
{
  while(getchar()!='\n');
}

void waitForEnter() 
 {
    clearbuffer();
    printf("\nPress Enter to continue...");
    getchar();
    
}

float getRate(int pcNo) {
     //GAMING_RATE=200/h, NORMAL_RATE=100/h
    int rate=(pcNo >= GAMING_START) ? GAMING_RATE : NORMAL_RATE; 
    return rate;
}


int readInt(const char *prompt, int min, int max) // to get the valid  choice b/w 0 and 10 
{
  int value;
  while (1)
  {
    printf("%s", prompt);
    scanf("%d",&value);
    if (value >= min && value <= max)
    {
      return value;
    }
    clearbuffer(); //To clear buffer, incase of invalid input 
    
    printf("Invalid input! Enter a number between %d and %d.\n", min, max);
  }
}

/* Returns 1 if no active customer is using this PC */
int isPcFree(int pcNo) {
    int i;
    for (i = 0; i < count; i++) {
        if (customers[i].active && customers[i].pcNo == pcNo)
            return 0;
    }
    return 1;
}

/* Gives a new unique ID (biggest existing ID + 1) */
int nextId(void) {
    int i, max = 0;
    for (i = 0; i < count; i++) {
        if (customers[i].id > max) max = customers[i].id;
    }
    return max + 1;
}

/*                            Getting Customer Name*/
// 
//char *ptrName means we can modify or initilizd the array of size 50
/*Here *ptrName is a pointer that recive the address of 1st element of array name char name[50];
now getchar receive the name that we entered via keyboard if we input Ali khan so 1st 'A' will got by ch it will store indirectly(means *ptrName accessing the array 1st element address) in the char name[50] array at index [0]  */
void CustomerName(char *ptrName)  //eqvilent to void CustomerName(char name[]) 
{ 
  int i, valid;
  char ch;
  do
  {
    i=0;
    valid=1;
    printf("Enter Customer name: ");
    while ((ch=getchar())!='\n' && i<49)
    {
      if (!((ch>='A' && ch<='Z')||(ch>='a' && ch<='z')||(ch==' ')))
      {
        valid=0;
      }

      ptrName[i]=ch;     //eqvilent to name[i]=ch;
      i++;
      
    }

    ptrName[i]='\0';

    if(i==0) valid=0; //it ensure that empty name isn't allowed means admin press enter without entering name 

    if (!valid)
      printf("Invalid Name!Try Again.\n");
    
  } while (!valid);
}

/* Linear search. Returns array index, or -1 if not found. */
int findById(int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (customers[i].id == id) 
        return i; //return i which equall to id and  cutomer position in the array if id matched in the array of structures
    }
    return -1; // return -1 if id does't matched in the array of structures
}

/* Converts a time_t value into text like 14-11-2026 03:45 */
void formatTime(time_t t, char *buf) {
    struct tm *info = localtime(&t);
    strftime(buf,20, "%d-%m-%Y %H:%M", info);
}


/*<===========================================================================================>
 *                                     PC STATUS
 <============================================================================================>*/

void showPCstatus(void){
    int pc;

     printf("\033[1m\033[31m<-----------\033[1m PC Status---------------->\033[0m\n");
     printf("PC\tType\tRate/hr\t  Status\n");
     printf("-----------------------------------\n");

    
    for (pc = 1; pc <= TOTAL_PCS; pc++) //TOTAL_PCS=10
    {
      float rate=getRate(pc);
      printf("%d",pc);
      printf("\t%s",(pc >= GAMING_START) ? "Gaming" : "Normal"); //pc=normal & gaming GAMING_START=8,9,10
      printf("\t%5.0f",rate);
      printf("\t%6s\n",isPcFree(pc) ? "FREE" : "BUSY"); //status of pc
      
    }

}

/*<===========================================================================================>
 *                                    CHECK-IN CUSTOMER
 <============================================================================================>*/
void checkIn(void) {
    Customer c; // c is a structure variable having type Customer
    int pc;

    clearScreen();
    printf("\n\n<==========CHECK-IN CUSTOMER==========>\n");

    if (count >= MAX_CUSTOMERS) {
        printf("Record storage is full! Delete old records first.\n");
        waitForEnter();
        return;
    }

    showPCstatus();
    printf("\n");

    c.id = nextId();
    /*needs to clear buffer because prevoius input was number'\n'  before calling fn.CustomerName ,so number of previous input got by getchar in readint and stored in choice variable used in switch but '\n' still there in the buffer thus after calling fn.CustomerName that '\n' instantly consumed by getchar which match the condition before we enter any name to it*/
    clearbuffer(); 
    CustomerName(c.name); 
    /*here we are passing c.name(name of array) which decays to a pointer when passes as an argument to a function. Or we can say c.name converted to &c.name[0] recevied by char *ptrName and *ptrName  eqvilent to &c.name[0]. 
    c.name decays to a pointer to the  1st character of array */
    pc = readInt("\nChoose PC number: ", 1, TOTAL_PCS);

    if (!isPcFree(pc)) {
        printf("\nSorry, PC %d is already busy!\n", pc);
        waitForEnter();
        return; //why return?
    }

    c.pcNo       = pc;
    c.loginTime  = time(NULL);
    c.logoutTime = 0;
    c.minutes    = 0;
    c.bill       = 0;
    c.active     = 1;

    customers[count] = c;
    count++;
   // saveData();

    printf("\nCheck-in successful!\n");
    printf("Customer ID : %d  (remember this for checkout)\n", c.id);
    printf("PC Number   : %d\n", c.pcNo);
    waitForEnter();
}
/*<===========================================================================================>
 *                                    CHECK-OUT CUSTOMER
 <============================================================================================>*/
void checkOut(void) {
    int id, id_found, mins;
    long totallSeconds;
    Customer *c;    /*c is pointer to a structure c is a pointer having type Customer ,and it ia pointing towards customer record*/

    clearScreen();
    printf("========== CHECK-OUT CUSTOMER ==========\n");

    id  = readInt("Enter customer ID: ", 1, 999999); // enter that unique id assigned to a customer during checkin.
   id_found = findById(id);

    if (id_found== -1) {
        printf("\nNo customer found with ID %d.\n", id);
        waitForEnter();
        return;
    }

    c = &customers[id_found]; //here let say we got the id=1 matched at i=0 it means at index 0 customer 1 is there having id=1 so this "c = &customers[id_found];"  will recive that index which is 0 "c = &customers[0];" and we have bsically given the address of that customer to a pointer now pointer can doo chnages directly according.here we use arrow operator

    if (!c->active) {
        printf("\nThis customer has already checked out.\n");
        waitForEnter();
        return;
    }

    c->logoutTime = time(NULL);
    //difftime return type always double,here we are explicity converting double(fractional) into int(specificaly long it)  coz we dont want fractional seconds we want seconds in integer form to calculate bill
    totallSeconds = (long)difftime(c->logoutTime, c->loginTime); 
    
    mins = totallSeconds/ 60;     
    if (totallSeconds % 60!=0) mins++; // minimum charge: 1 minute ,if customer use pc for less than 60 seconds we will charge for 1  min 

    c->minutes = mins;
    c->bill    = mins * (getRate(c->pcNo) / 60.0f);
    c->active  = 0;
    //saveData();

    printReceipt(*c);
    waitForEnter();
}
/*<===========================================================================================>
 *                                       GENERATING  RECEIPT
 <============================================================================================>*/

void printReceipt(Customer c) {
    char inTime[20], outTime[20];
    formatTime(c.loginTime,  inTime);     //sizeof(inTime)=20 size of array
    formatTime(c.logoutTime, outTime);

    printf("\n=====================================\n");
    printf("          CYBER CAFE RECEIPT\n");
    printf("=====================================\n");
    printf("Customer ID : %d\n", c.id);
    printf("Name        : %s\n", c.name);
    printf("PC Number   : %d (%s)\n", c.pcNo, (c.pcNo >= GAMING_START) ? "Gaming" : "Normal");
    printf("Login time  : %s\n", inTime);
    printf("Logout time : %s\n", outTime);
    printf("Time used   : %d min\n", c.minutes);
    printf("Rate        : Rs %.0f / hour\n", getRate(c.pcNo));
    printf("-------------------------------------\n");
    printf("TOTAL BILL  : Rs %.2f\n", c.bill);
    printf("=====================================\n");
    printf("      Thank you! Visit again.\n");
}




int main()
{

  int choice;
  // load data
  // login

  clearScreen();
  do
  {
    //<-------------------Header------------------>
    printf("\n\n===============================================================================\n");
    printf("\033[1m\033[31m <---------------------------\033[1mWELCOME TO CYBER CAFE---------------------------->\033[0m\n");
    printf("===============================================================================");

    // <-------------------Menu------------------>
    printf("\n1:PC status(Free/Busy)");
    printf("\n2:Check-In Customer");
    printf("\n3:Check-Out Customer(Generating Bill)");
    printf("\n4:View All Records");
    printf("\n5:Delete a Record");
    printf("\n6:Today's Income Report");
    printf("\n7:View Rates/Price list");
    printf("\n8:Change hourly rate");
    printf("\n0:Exit");
    printf("<----------------------------------------------------------------------->\n");
    
    choice = readInt("Enter your choice: ", 0, 9);
   

    clearScreen();
    switch (choice)
    {
    case 1:
           showPCstatus();
           waitForEnter();
           clearScreen();
      break;
    case 2: 
          checkIn();
          clearScreen();
      break;
    case 3:
         checkOut();
      break;
    case 4:
      printf("Im case 4\n");
      break;
    case 5:
      printf("Im case 5\n");
      break;
    case 6:
      printf("Im case 6\n");
      break;
    case 7:
      printf("Im case 7\n");
      break;
    case 8:
      printf("Im case 8\n");
      break;
    case 9:
      printf("Im case 9\n");
      break;
    case 10:
      printf("Im case 10\n");
      break;
    default:
      printf("GoodBye!\n");
      break;
    }

  } while (choice != 0);

  // saveData();

  return 0;
}
