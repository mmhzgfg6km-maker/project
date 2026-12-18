#include <stdio.h>
#include <string.h>
#define SIZE 100
#define PRICE_PER_SHEET 2.0
#define URGENTRATE 0.25

void clear_input_line(void);
void banner(void);
void show_menu(void);
void read_customer(int i);
void calculate_total(int i);
void print_customer(int i);
void add_customer(void);
void search_id(int key, int *pos, int *found);
void search_name(void);
void update_customer(void);
void delete_customer(void);
void list_customers(void);
void report(void);
void save_to_file(void);
void load_from_file(void);

int customer_no[SIZE],pages[SIZE],copies[SIZE];
int duplex[SIZE],urgent[SIZE],sheets[SIZE];
double charge[SIZE],extra_fee[SIZE],total[SIZE];
int n = 0;
char customer_name[SIZE][50];

void clear_input_line(void)
{int c;
 while ((c = getchar()) != '\n' && c != EOF);
}

void banner(void)
{printf("======= PHOTOCOPY AND PRINT SHOP =======\n");}

void show_menu(void)
{  printf("1.Add customer\n");
    printf("2.Search customer by serial no\n");
    printf("3. Search customer by name\n");
    printf("4.Update customer\n");
    printf("5.Delete customer\n");
    printf("6.Show customers\n");
    printf("7. Show report\n");
    printf("8. Exit\n");

}

void read_customer(int i)
{printf("Customer number: ");

    while (scanf("%d", &customer_no[i]) != 1 || customer_no[i] < 1)
    {clear_input_line();
    printf("Invalid input. Customer number: ");}
     printf("Customer name: ");
    scanf(" %49[^\n]",customer_name[i]);

printf("Pages: ");

while (scanf("%d",&pages[i]) != 1 || pages[i]<1)
{ clear_input_line();
  printf("Invalid input. Pages: ");}

printf("Copies: ");

while (scanf("%d", &copies[i]) != 1 || copies[i]< 1)
{ clear_input_line();
  printf("Invalid input, Copies: "); }

printf("Duplex? (1=yes, 0=no): ");
    
while (scanf("%d",&duplex[i]) !=1 || (duplex[i] !=1 && duplex[i] !=0))
    {clear_input_line();
    printf("Invalid input.Enter 1 or 0: ");
    }
printf("Urgent? (1=yes, 0=no): ");
    
while (scanf("%d",&urgent[i]) !=1 || (urgent[i] !=1 && urgent[i] != 0))
    { clear_input_line();
        printf("Invalid input.Enter 1 or 0: ");}
}


void calculate_total(int i)
{
    sheets[i]=pages[i];
sheets[i]=sheets[i] - duplex[i] * (pages[i] / 2);
    sheets[i] =sheets[i] * copies[i];
charge[i] =sheets[i] * PRICE_PER_SHEET;
extra_fee[i]=charge[i] * URGENTRATE * urgent[i];
total[i] =charge[i] + extra_fee[i];
}


void print_customer(int i)
{printf("\nCustomer number: %d\n", customer_no[i]);
printf("Customer name:%s\n",customer_name[i]);
printf("Pages: %d\n",pages[i]);
printf("Copies: %d\n",copies[i]);
printf("Duplex: %d\n",duplex[i]);
printf("Urgent: %d\n",urgent[i]);
printf("Sheets: %d\n",sheets[i]);
printf("Charge: %.2f\n",charge[i]);
printf("Urgent fee: %.2f\n",extra_fee[i]);
  printf("Total: %.2f\n",total[i]);
}

void search_id(int key,int *pos,int *found)
{ int i;
  
    *found = 0;
    *pos = -1;

    for (i = 0; i <n;i++)
    {if (customer_no[i] == key)
    { *pos = i;
     *found = 1;
    return;}}
}
void search_name(void)
{ char key[50];
  int i,found = 0;

printf("Enter customer name: ");
scanf(" %49[^\n]",key);

    for (i =0;i < n;i++)
    { if (strstr(customer_name[i], key) != NULL)
    { print_customer(i);
      found =1; }
    }
    if (found == 0)
    {printf("Customer not found.\n");}
}

void add_customer(void)
{ int pos,found;
  
    if (n == SIZE) {
    printf("Customer limit reached.\n");
    return;}
    
    read_customer(n);
search_id(customer_no[n], &pos, &found);

 if (found)
{ printf("Customer number already exists.\n");}
else
{ calculate_total(n);
  print_customer(n);
   n++;
 printf("Customer added successfully.\n"); }
}

void update_customer(void)
{ int key,pos,found;

    printf("Enter customer number: ");
    scanf("%d",&key);

 search_id(key,&pos,&found);

if (found)
 {printf("New customer name: ");
    scanf(" %49[^\n]", customer_name[pos]);
    printf("Pages: ");
    scanf("%d", &pages[pos]);

    printf("Copies: ");
    scanf("%d", &copies[pos]);

    printf("Duplex? (1=yes, 0=no): ");
    scanf("%d", &duplex[pos]);

    printf("Urgent? (1=yes, 0=no): ");
    scanf("%d", &urgent[pos]);

    calculate_total(pos);
    printf("Customer updated successfully.\n");}
    else
    {printf("Customer not found.\n");}
}
void delete_customer(void)
{int key,pos,found,i;

    printf("Enter customer number to delete: ");
    scanf("%d",&key);

    search_id(key, &pos, &found);

    if (found)
    {for (i = pos;i < n - 1;i++)
    {customer_no[i] =customer_no[i + 1];
    strcpy(customer_name[i],customer_name[i + 1]);
    pages[i] =pages[i + 1];
    copies[i] =copies[i + 1];
        duplex[i] =duplex[i + 1];
    urgent[i] =urgent[i + 1];
    sheets[i] =sheets[i + 1];
    charge[i] =charge[i + 1];
     extra_fee[i] =extra_fee[i + 1];
    total[i] =total[i + 1];
        }
    n--;
    printf("Customer deleted successfully.\n");
    }
    else
    {printf("Customer not found.\n");}
}

void list_customers(void)
{int i;

    if (n == 0)
    {printf("No customers entered yet.\n");}
    else
    {for (i = 0;i < n; i++)
        {print_customer(i); }
    }
}

void report(void)
{int count[2][2] = {0};
int i;

    for (i = 0; i < n; i++)
    {count[urgent[i]][duplex[i]]++; }

    printf("CUSTOMER REPORT\n");
    printf("Not urgent, one side: %d\n", count[0][0]);
    printf("Not urgent, duplex: %d\n", count[0][1]);
    printf("Urgent, one side: %d\n", count[1][0]);
    printf("Urgent, duplex: %d\n", count[1][1]);
}

void save_to_file(void)
{FILE *fp;
int i;

fp = fopen("customers.txt","w");

 if (fp == NULL)
{printf("Cannot open file.\n");
return;}

 for (i = 0;i < n; i++)
    {fprintf(fp,"%d|%s|%d|%d|%d|%d\n",customer_no[i],customer_name[i],pages[i],copies[i],duplex[i],urgent[i]);
    }
  fclose(fp);
    printf("Data saved successfully.\n");
}

void load_from_file(void)
{FILE *fp;

fp = fopen("customers.txt", "r");
n = 0;

if (fp == NULL)
{return;}

 while (n < SIZE && fscanf(fp, "%d|%49[^|]|%d|%d|%d|%d\n",&customer_no[n],customer_name[n],&pages[n],&copies[n],&duplex[n],&urgent[n]) == 6)
    {calculate_total(n);
     n++;}
fclose(fp);
}


int main(void)
{ int choice =0;
  int key,pos,found;

load_from_file();
banner();

printf("Loaded %d customer records.\n",n);

while (choice != 8) {
show_menu();

printf("Enter choice: ");

if (scanf("%d", &choice) != 1){
    clear_input_line();
    choice = 0;}

 switch (choice) {
    case 1: add_customer();
        break;
     case 2:
     printf("Enter customer number: ");
    scanf("%d",&key);

    search_id(key, &pos, &found);

    if (found)
    { print_customer(pos);}
    else
  {printf("Customer not found.\n"); }
   break;
     case 3: search_name();
    break;
    case 4: update_customer();
    break;
    case 5:delete_customer();
        break;

    case 6: list_customers();
    break;

    case 7: report();
    break;

    case 8: save_to_file();
    printf("Goodbye.\n");
    break;

    default: printf("Invalid choice. Choose 1-6.\n");
    }
    }

    return 0;
}

