#include <stdio.h>
#include <stdlib.h>
#include<time.h>


//<---------------------------Constants----------------------------------------->
#define MAX_CUSTOMERS 1000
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
} Customer;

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
void readString(const char *prompt, char *dest);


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

/* Reads a non-empty line of text (names can have spaces). */
// const char *prompt means that through this pointer we cant modify the characters stored in array, but char *dest means we can modify or initilizd the array of size 50
void readString(const char *prompt, char *dest) 
{ 
  int i=0;
  char ch;
  printf("%s",prompt);
  
    while ((ch=getchar())!='\n' && i<49) 
    {
      dest[i]=ch;
      i++;
    }
    dest[i]='\0';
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
    Customer c;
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
    /*needs to clear buffer because prevoius input was number'\n'  before calling readString ,so number of previous input got by getchar in readint and stored in choice variable used in switch but '\n' still there in the buffer thus after calling readString that '\n' instantly consumed by getchar which match the condition before we enter any name to it*/
    clearbuffer(); 
    readString("Customer name: ", c.name);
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
    printf("\n7:Search Active Session(by pc number)");
    printf("\n8:View Rates/Price list");
    printf("\n9:Change hourly rate");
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
      printf("Im case 3\n");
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
