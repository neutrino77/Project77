#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_CUSTOMERS 200
#define TOTAL_PCS 10
#define GAMING_START 8
#define NORMAL_RATE 100.0
#define GAMING_RATE 200.0
typedef struct
{
  int id;
  char name[50];
  int pcNo;
  time_t loginTime;
  time_t logoutTime;
  int minutes;
  float bill;
  int active;
} Customer;
Customer customers[MAX_CUSTOMERS];
int count = 0;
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
void clearScreen(void)
{
  system("cls");
}
void clearbuffer()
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
  int rate = (pcNo >= GAMING_START) ? GAMING_RATE : NORMAL_RATE;
  return rate;
}
int readInt(int min, int max)
{
  int value;
  while (1)
  {
    scanf("%d", &value);
    if (value >= min && value <= max)
    {
      return value;
    }
    clearbuffer();
    printf("Invalid input! Enter a number between %d and %d.\n", min, max);
  }
}
int isPcFree(int pcNo)
{
  int i;
  for (i = 0; i < count; i++)
  {
    if (customers[i].active && customers[i].pcNo == pcNo)
      return 0;
  }
  return 1;
}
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
void CustomerName(char *ptrName)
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
      if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || (ch == ' ')))
      {
        valid = 0;
      }
      ptrName[i] = ch;
      i++;
    }
    ptrName[i] = '\0';
    if (i == 0)
      valid = 0;
    if (!valid)
      printf("Invalid Name!Try Again.\n");
  } while (!valid);
}
int findById(int id)
{
  int i;
  for (i = 0; i < count; i++)
  {
    if (customers[i].id == id)
      return i;
  }
  return -1;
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
int login(void)
{
}
void showPCstatus(void)
{
  int pc;
  printf("<-----------PC Status---------------->\n");
  printf("PC\tType\tRate/hr\t  Status\n");
  printf("-----------------------------------\n");
  for (pc = 1; pc <= TOTAL_PCS; pc++)
  {
    float rate = getRate(pc);
    printf("%d", pc);
    printf("\t%s", (pc >= GAMING_START) ? "Gaming" : "Normal");
    printf("\t%5.0f", rate);
    printf("\t%6s\n", isPcFree(pc) ? "FREE" : "BUSY");
  }
}
void checkIn(void)
{
  Customer c;
  int pc;
  clearScreen();
  printf("\n\n<==========CHECK-IN CUSTOMER==========>\n");
  if (count >= MAX_CUSTOMERS)
  {
    printf("Record storage is full! Delete old records first.\n");
    waitForEnter();
    return;
  }
  showPCstatus();
  printf("\n");
  c.id = nextId();
  clearbuffer();
  CustomerName(c.name);
  printf("\nChoose PC number: ");
  pc = readInt(1, TOTAL_PCS);
  if (!isPcFree(pc))
  {
    printf("\nSorry, PC %d is already busy!\n", pc);
    return;
  }
  c.pcNo = pc;
  c.loginTime = time(NULL);
  c.logoutTime = 0;
  c.minutes = 0;
  c.bill = 0;
  c.active = 1;
  customers[count] = c;
  count++;
  printf("\nCheck-in successful!\n");
  printf("Customer ID : %d  (remember this for checkout)\n", c.id);
  printf("PC Number   : %d\n", c.pcNo);
}
void checkOut(void)
{
  int id, id_found, mins;
  long totallSeconds;
  Customer *c;
  clearScreen();
  printf("========== CHECK-OUT CUSTOMER ==========\n");
  printf("Enter customer ID: ");
  id = readInt(1, 999999);
  id_found = findById(id);
  if (id_found == -1)
  {
    printf("\nNo customer found with ID %d.\n", id);
    return;
  }
  c = &customers[id_found];
  if (!c->active)
  {
    printf("\nThis customer has already checked out.\n");
    waitForEnter();
    return;
  }
  c->logoutTime = time(NULL);
  totallSeconds = (long)difftime(c->logoutTime, c->loginTime);
  mins = totallSeconds / 60;
  if (totallSeconds % 60 != 0)
    mins++;
  c->minutes = mins;
  c->bill = mins * (getRate(c->pcNo) / 60.0);
  c->active = 0;
  printReceipt(*c);
}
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
  clearbuffer();
  printf("\n");
  printHeader();
  printRow(customers[id_found]);
  printf("\nDelete this record? (y/n): ");
  scanf("%c", &confirm);
  if (confirm == 'y' || confirm == 'Y')
  {
    for (i = id_found; i < count - 1; i++)
    {
      customers[i] = customers[i + 1];
    }
    count--;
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
      waitForEnter();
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
  return 0;
}
