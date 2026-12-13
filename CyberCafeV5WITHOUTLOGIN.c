#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//<---------------------------Constants----------------------------------------->
#define MAX_CUSTOMERS 200
#define TOTAL_PCS 10
#define GAMING_START 8    /* PCs 8,9,10 are gaming PCs */
#define NORMAL_RATE 100.0 /* Rs per hour */
#define GAMING_RATE 200.0 /* Rs per hour */

/* ---------------- Data structure ---------------- */
typedef struct
{
  int id;
  char name[50]; // size of characters in customers name upto 49 last one will be '\0'
  int pcNo;
  time_t loginTime;
  time_t logoutTime;
  int minutes; /* total minutes used (after checkout) */
  float bill;  /* total bill (after checkout) */
  int active;  /* 1 = still using PC, 0 = checked out */
} Customer;    // Customer is a datatype AND customers is an array of Customer structures.

/* All customers are kept in this array while the program runs */
// Customer=Struct datatype,customers=Array name ,[MAX_CUSTOMERS]=[200](this statment combines array with structure it means that here we declared an array of size 200 which can store 200 customers structures(id,name etc))
Customer customers[MAX_CUSTOMERS];
int count = 0;

// <-------------------------------Function prototypes--------------------------->
void clearScreen(void);
int login(void);
void clearbuffer();
void waitForEnter();
int readInt(int min, int max);
float getRate(int pcNo);
int isPcFree(int pcNo);
void checkIn(void);
void CustomerName(char *ptrName);
void checkOut(void);
int nextId(void);
int findById(int id);
void printReceipt(Customer c);
void printHeader(void);
void delRec(void);

// <-------------------Function Definitions---------------------------------------->

void clearScreen(void) // To Clear prevoius output
{
  system("cls");
}

void clearbuffer() // to clear buffer
{
  while (getchar() != '\n')
    ;
}

void waitForEnter()
{
  clearbuffer();
  printf("\nPress Enter to continue...");
  getchar();
}

float getRate(int pcNo)
{
  // GAMING_RATE=200/h, NORMAL_RATE=100/h, GAMING_START=8
  int rate = (pcNo >= GAMING_START) ? GAMING_RATE : NORMAL_RATE;
  return rate;
}

int readInt(int min, int max) // to get the valid  choice b/w min and max
{
  int value;
  while (1)
  {
    scanf("%d", &value);
    if (value >= min && value <= max)
    {
      return value;
    }
    clearbuffer(); // To clear buffer, incase of invalid input

    printf("Invalid input! Enter a number between %d and %d.\n", min, max);
  }
}

// Return 1=PC free & Return 0=PC busy
int isPcFree(int pcNo)
{
  int i;
  for (i = 0; i < count; i++) // or i<=MAX_CUSTOMERS-1
  {
    if (customers[i].active && customers[i].pcNo == pcNo)
      return 0;
  }
  return 1;
}

/* Gives a new unique ID (biggest existing ID + 1) */
int nextId(void)
{
  int i, max = 0;
  for (i = 0; i < count; i++)
  {
    if (customers[i].id > max)
      max = customers[i].id;
  }
  return max + 1;
}

/*                            Getting Customer Name*/
//
// char *ptrName means we can modify or initilizd the array of size 50
/*Here *ptrName is a pointer that recive the address of 1st element of array name char name[50];
now getchar receive the name that we entered via keyboard if we input Ali khan so 1st 'A' will got by ch it will store indirectly(means *ptrName accessing the array 1st element address) in the char name[50] array at index [0]  */

void CustomerName(char *ptrName) // eqvilent to void CustomerName(char name[])
{
  int i, valid;
  char ch;
  do
  {
    i = 0;
    valid = 1;
    printf("Enter Customer name: ");
    while ((ch = getchar()) != '\n' && i < 49)
    {
      // if input is b/w A & Z OR a & z OR space then if cond will be false and vice versa
      if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || (ch == ' ')))
      {
        valid = 0;
      }

      ptrName[i] = ch; // eqvilent to name[i]=ch;
      i++;
    }

    ptrName[i] = '\0';

    if (i == 0)
      valid = 0; // it ensure that empty name isn't allowed means if admin press enter without entering name

    if (!valid) // if valid is 0 it means either the input has other character than alphbts and space or the name is empty
      printf("Invalid Name!Try Again.\n");

  } while (!valid);
}

/* Linear search. Returns array index, or -1 if not found. */
int findById(int id)
{
  int i;
  for (i = 0; i < count; i++)
  {
    if (customers[i].id == id)
      return i; // return i which equall to id and  cutomer position in the array if id matched in the array of structures
  }
  return -1; // return -1 if id does't matched in the array of structures
}

void printHeader(void)
{
  printf("%s\t%s\t%s\t%s\t%s\t%s\n", "ID", "Name", "PC", "Mins", "Bill(Rs)", "Status");
  printf("--------------------------------------------------------------------------------\n");
}

void printRow(Customer c)
{

  if (c.active)
  {
    printf("%d\t%s\t%d\t%2s\t%4s\t%14s\n", c.id, c.name, c.pcNo, "-", "-", "ACTIVE");
  }
  else
  {
    printf("%d\t%s\t%d\t%2d\t%.2f\t%13s\n", c.id, c.name, c.pcNo, c.minutes, c.bill, "DONE");
  }
}
//                               <========== ADMIN LOGIN ==========>
int login(void)
{
}

/*<===========================================================================================>
 *                                     PC STATUS
 <============================================================================================>*/

void showPCstatus(void)
{
  int pc;

  printf("<-----------PC Status---------------->\n");
  printf("PC\tType\tRate/hr\t  Status\n");
  printf("-----------------------------------\n");

  for (pc = 1; pc <= TOTAL_PCS; pc++) // TOTAL_PCS=10
  {
    float rate = getRate(pc);
    printf("%d", pc);
    printf("\t%s", (pc >= GAMING_START) ? "Gaming" : "Normal"); // Normal_pc=upto 7 & GAMING_START=8
    printf("\t%5.0f", rate);
    printf("\t%6s\n", isPcFree(pc) ? "FREE" : "BUSY"); // status of pc
  }
}

/*<===========================================================================================>
 *                                    CHECK-IN CUSTOMER
 <============================================================================================>*/
void checkIn(void)
{
  Customer c; // c is a structure variable having type Customer
  int pc;

  clearScreen(); // to clear the menu
  printf("\n\n<==========CHECK-IN CUSTOMER==========>\n");

  if (count >= MAX_CUSTOMERS) // count is a global var
  {
    printf("Record storage is full! Delete old records first.\n");
    waitForEnter();
    return;
  }

  showPCstatus();
  printf("\n");

  c.id = nextId();
  /*needs to clear buffer because prevoius input was '2''\n'  before calling fn.CustomerName ,so '2' of previous input got by getchar in readint and stored in choice variable used in switch but '\n' still there in the buffer thus after calling fn.CustomerName there '\n' instantly consume by getchar which match the condition before we enter any name to it*/
  clearbuffer();
  CustomerName(c.name);
  /*here we are passing c.name("name" is name of array of size [50] mentioned in struct) which decays to a pointer when passes as an argument to a function. Or we can say c.name converted to (address)&c.name[0] recevied by   char *ptrName.
  c.name decays to a pointer to the  1st character of array */
  printf("\nChoose PC number: ");
  pc = readInt(1, TOTAL_PCS); // min=1, max=10

  if (!isPcFree(pc))
  {
    printf("\nSorry, PC %d is already busy!\n", pc);
    return; // returned to the main menu
  }

  c.pcNo = pc;
  c.loginTime = time(NULL); // take timme in seconds since 1 jan 1970
  c.logoutTime = 0;
  c.minutes = 0;
  c.bill = 0;
  c.active = 1;

  customers[count] = c; // when customer 1st checkin count becom 1 number of customers=count value
  count++;
  // saveData();

  printf("\nCheck-in successful!\n");
  printf("Customer ID : %d  (remember this for checkout)\n", c.id);
  printf("PC Number   : %d\n", c.pcNo);
}
/*<===========================================================================================>
 *                                    CHECK-OUT CUSTOMER
 <============================================================================================>*/
void checkOut(void)
{
  int id, id_found, mins;
  long totallSeconds;
  Customer *c; /*c is pointer to a structure c is a pointer having type Customer ,and it is pointing towards customer record*/

  clearScreen();
  printf("========== CHECK-OUT CUSTOMER ==========\n");

  printf("Enter customer ID: ");
  id = readInt(1, 999999); // enter that unique id assigned to a customer during checkin.
  id_found = findById(id);

  if (id_found == -1)
  {
    printf("\nNo customer found with ID %d.\n", id);
    return;
  }

  c = &customers[id_found]; // c is a pointer here , AND let say we got the id=1 matched at i=0 it means at index 0 customer 1 is there having id=1 so this "c = &customers[id_found];"  will recive that index which is 0 "c = &customers[0];" and we have bsically given the address of that customer to a pointer now pointer can doo chnages directly accordingly.(-> arrow operator)

  if (!c->active)
  {
    printf("\nThis customer has already checked out.\n");
    waitForEnter();
    return;
  }

  c->logoutTime = time(NULL);
  // difftime return type always double,here we are explicity converting double(fractional) into int(specificaly long int)  coz we dont want fractional seconds we want seconds in integer form to calculate bill
  totallSeconds = (long)difftime(c->logoutTime, c->loginTime);

  mins = totallSeconds / 60;
  if (totallSeconds % 60 != 0)
    mins++; // minimum charge: 1 minute ,if customer use pc for less than 60 seconds we will charge for 1  min

  c->minutes = mins;
  c->bill = mins * (getRate(c->pcNo) / 60.0);
  c->active = 0;
  // saveData();

  printReceipt(*c); // pass by value (values of each field modified by -> in checkout passed to fn.printReceipt)
}
/*<===========================================================================================>
 *                                       GENERATING  RECEIPT
 <============================================================================================>*/

void printReceipt(Customer c)
{
  printf("\n=====================================\n");
  printf("          CYBER CAFE RECEIPT\n");
  printf("=====================================\n");
  printf("Customer ID : %d\n", c.id);
  printf("Name        : %s\n", c.name);
  printf("PC Number   : %d (%s)\n", c.pcNo, (c.pcNo >= GAMING_START) ? "Gaming" : "Normal");
  printf("Time used   : %d min\n", c.minutes);
  printf("Rate        : Rs %.0f / hour\n", getRate(c.pcNo));
  printf("-------------------------------------\n");
  printf("TOTAL BILL  : Rs %.2f\n", c.bill);
  printf("=====================================\n");
  printf("      Thank you for visiting!  \n");
}
/*<===========================================================================================>
 *                                       DISPLAY ALL RECORDS
 <============================================================================================>*/

void viewRecords(void)
{
  int i;
  clearScreen();
  printf("========== ALL CUSTOMER RECORDS ==========\n\n");

  if (count == 0)
  {
    printf("No records found.\n");
  }
  else
  {
    printHeader();
    for (i = 0; i < count; i++)
      printRow(customers[i]);
    printf("\nTotal records: %d\n", count);
  }
}

void delRec(void)
{
  int id, id_found, i;
  char confirm;

  clearScreen();
  printf("========== DELETE RECORD ==========\n\n");

  printf("Enter customer ID to delete:");
  id = readInt(1, 999999);
  id_found = findById(id);

  if (id_found == -1)
  {
    printf("\nNo customer found with ID %d.\n", id);
    waitForEnter();
    return;
  }
  if (customers[id_found].active)
  {
    printf("\nThis customer is still using a PC. Check out first!\n");
    waitForEnter();
    return;
  }
  clearbuffer(); // 'id''\n' so '\n' removed from buffer
  printf("\n");
  printHeader();
  printRow(customers[id_found]);
  printf("\nDelete this record? (y/n): ");
  scanf("%c", &confirm);

  if (confirm == 'y' || confirm == 'Y')
  {
    for (i = id_found; i < count - 1; i++)
    { // shift records left in the array
      customers[i] = customers[i + 1];
    }
    count--;
    // saveData();
    printf("Record deleted.\n");
    waitForEnter();
  }
  else
  {
    printf("Deletion cancelled.\n");
    waitForEnter();
  }
}
int main()
{

  int choice;
  // load data
  clearScreen();
  do
  {
    char username[30];
    char password[30];

    printf("\n========== ADMIN LOGIN ==========\n");
    printf("Enter Username: ");
    scanf("%29s", username);
    printf("Enter Password: ");
    scanf("%29s", password);

    if (strcmp(username, "admin") == 0 &&
        strcmp(password, "1234") == 0)
    {
      printf("\nLogin Successful!\n");
      break;
    }
    else
    {
      printf("\nInvalid Username or Password!\nAccess Denied!");
      waitForEnter();
      clearScreen();
    }
  } while (1);

  clearScreen();
  do
  {
    printf("\n\n===============================================================================\n");
    printf("<---------------------------WELCOME TO CYBER CAFE---------------------------->\n");
    printf("===============================================================================");

    // <-------------------Menu------------------>
    printf("\n1:PC status(Free/Busy)");
    printf("\n2:Check-In Customer");
    printf("\n3:Check-Out Customer(Generating Bill)");
    printf("\n4:View All Records");
    printf("\n5:Delete a Record");
    printf("\n0:Exit");
    printf("<----------------------------------------------------------------------->\n");

    printf("Enter Choice: ");
    choice = readInt(0, 5);

    clearScreen();
    switch (choice)
    {
    case 1:
      showPCstatus();
      waitForEnter(); // during pc status '1''\n'
      clearScreen();
      break;
    case 2:
      checkIn();
      waitForEnter();
      clearScreen();
      break;
    case 3:
      checkOut();
      waitForEnter();
      clearScreen();
      break;
    case 4:
      viewRecords();
      waitForEnter();
      clearScreen();
      break;
    case 5:
      delRec();
      clearScreen();
      break;
    default:
      printf("\n\n\nGoodBye!\n\n\n");
      break;
    }

  } while (choice != 0);

  // saveData();

  return 0;
}
