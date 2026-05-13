#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct menuitem{
char foodname[50];
    int data;
    float price;
    struct menuitem* next;
};
struct order{
    struct menuitem* item;
    int quantity;
    char customer_name[100];
    char customer_id[20];
    struct order* next;
};
struct menuitem* head_menu= NULL;
struct order* head_order = NULL;
float total_sales = 0.0;

void adminmenu();
void customermenu();
struct menuitem* createmenuitem(int data, const char* foodname, float price);
void addmenuitem();
void deletemenuitem();
void updatemenuitem();
void displaymenu();
void displayorders();
void addorder();
void deleteorder();
void displaybill();
void freemenu();
void freeorders();
void admin();
void customer();
void mainmenu();
void displaytotalsales();
int admin_up(const char* username, const char* password);

void saveMenuToFile() {
    FILE* file = fopen("menu.txt", "w");
    if (!file) {
        printf("Error saving menu.\n");
        return;
    }
    struct menuitem* temp = head_menu;
    while (temp) {
        fprintf(file, "%d---------- %s---------- %.2f //-\n", temp->data, temp->foodname, temp->price);
        temp = temp->next;
    }
    fclose(file);
}

void saveOrdersToFile() {
    FILE* file = fopen("orders.txt", "w");
    if (!file) {
        printf("\n\n\t\t\t\t\t\t\tError saving orders.\n");
        return;
    }
    struct order* temp = head_order;
   while (temp) {
        fprintf(file, "Customer Name: %s\n", temp->customer_name);
        fprintf(file, "Customer ID: %s\n", temp->customer_id);
        fprintf(file, "Food Item: %s\n", temp->item->foodname);
        fprintf(file, "Quantity: %d\n", temp->quantity);
         fprintf(file, "--------------------------------------------\n");
        fprintf(file, "Total Price: %.2f\n", temp->item->price * temp->quantity);
       
        temp = temp->next;
    }
    fclose(file);
}
void saveTotalSalesToFile() {
    FILE* file = fopen("sales.txt", "w");
    if (!file) {
        printf("\n\n\t\t\t\t\t\t\tError ! to same save.\n");
        return;
    }
    fprintf(file, "Total Sales: %.2f\n", total_sales);
    fclose(file);
}

int main(){

 if (head_menu == NULL) {
    head_menu = createmenuitem(1, "Noodles", 100);
    head_menu->next = createmenuitem(2, "Fried Rice", 120);
    head_menu->next->next = createmenuitem(3, " Meat", 150);
    head_menu->next->next->next = createmenuitem(4, "Burger", 80);
    head_menu->next->next->next->next = createmenuitem(5, "Pizza", 150);
}

 while (1) {
          
    mainmenu();
    int choice;
    scanf("%d", &choice);

    switch (choice) {
    case 1: admin();
    break;
    case 2: customer(); 
    break;
    case 3:
     saveMenuToFile();
      saveOrdersToFile();
        saveTotalSalesToFile();
    freemenu();
        freeorders();
     printf("\n\t\t\t\t\t\t\tThank you for using the Restaurant Management System!\n");
    return 0;
    default:
     printf("\n\t\t\t\t\t\t\tInvalid choice. Please try again.\n");
        }
    }
}

struct menuitem* createmenuitem(int data, const char* foodname, float price) {
    struct menuitem* newitem = (struct menuitem*)malloc(sizeof(struct menuitem));
    newitem->data = data;
    strcpy(newitem->foodname, foodname);
    newitem->price = price;
    newitem->next = NULL;
    return newitem;
}
void displaymenu(){
    printf(" \t\t\t\t\t\t\t-----------------ITEM  MENU------------------\n");
    struct menuitem* temp = head_menu;
    while (temp != NULL) {
        printf("\n\t\t\t\t\t\t\t%d.---------- %s----------%.2f//-\n", temp->data, temp->foodname, temp->price);
        temp = temp->next;
    }
}
void addmenuitem() {
    int num;
    char name[50];
    float price;
    printf("\n\t\t\t\t\t\t\tEnter serial number of the food item: ");
    scanf("%d", &num);
    printf("\n\t\t\t\t\t\t\tEnter food item name: ");
    scanf("%s", name);
    printf("\n\t\t\t\t\t\t\tEnter price: ");
    scanf("%f", &price);
    struct menuitem* newitem = createmenuitem(num, name, price);
    if (head_menu == NULL) {
        head_menu = newitem;
    } else {
        struct menuitem* temp = head_menu;
        while (temp->next != NULL) {
            temp = temp->next; 
        }
        temp->next = newitem;
    }
   saveMenuToFile();
    printf("\n\t\t\t\t\t\t\tNew food item added to the list!\n");
}

void deletemenuitem(){
    int num;
    printf("\n\t\t\t\t\t\t\tEnter serial number of the food item to delete: ");
    scanf("%d", &num);
    struct menuitem *temp = head_menu, *prev = NULL;
    while (temp != NULL && temp->data != num) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("\n\t\t\t\t\t\t\tFood item with given serial number doesn't exist!\n");
        return;
    }
    if (prev == NULL) {
        head_menu = temp->next;
    } 
    else {
        prev->next = temp->next;
    }
    free(temp);
   saveMenuToFile();
    printf("\n\t\t\t\t\t\t\tFood item deleted successfully!\n");
     }

void updatemenuitem(){
    int num;
    printf("\n\t\t\t\t\t\t\tEnter serial number of the food item to update: ");
    scanf("%d", &num);
    struct menuitem* temp = head_menu;
    while (temp != NULL && temp->data != num) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("\n\t\t\t\t\t\t\tFood item with given serial number doesn't exist!\n");
        return;
    }
    char new_name[50];
    float new_price;
    printf("\n\t\t\t\t\t\t\tEnter new food name (current: %s): ", temp->foodname);
    scanf("%s", new_name);
    printf("\n\t\t\t\t\t\t\tEnter new price (current: %.2f //-): ", temp->price);
    scanf("%f", &new_price);
    strcpy(temp->foodname, new_name);
    temp->price = new_price;

    printf("\n\t\t\t\t\t\t\tFood item updated successfully!\n");
      saveMenuToFile();
}

void displayorders() {
    if (head_order == NULL) {
        printf("\n\t\t\t\t\t\t\tNo orders placed.\n");
        return;
    }
    printf("\n\t\t\t\t\t\t\tOrders:\n");
    struct order* temp = head_order;
    while (temp != NULL) {
        printf("\n\t\t\t\t\t\t\tCustomer name: %s,\n\n\t\t\t\t\t\t\t ID: %s \n", temp->customer_name, temp->customer_id);
        printf("\n\t\t\t\t\t\t\t%s x %d - $%.2f\n", temp->item->foodname, temp->quantity, temp->item->price * temp->quantity);     
        temp = temp->next;
    }
}
void addorder() {
    if (head_menu == NULL) {
        printf("\n\t\t\t\t\t\t\tMenu is empty. Please add items to the menu first.\n");
        return;
    }

    char add_more;
    do {
        displaymenu();

        int num, quantity;
        char customer_name[100];
        char customer_id[20]; 
        printf("\n\t\t\t\t\t\t\tEnter serial number of the food item to order: ");
        scanf("%d", &num);

        struct menuitem* menu_item = head_menu;
        while (menu_item != NULL && menu_item->data != num) {
            menu_item = menu_item->next;
        }

        if (menu_item == NULL) {
            printf("\n\t\t\t\t\t\t\tInvalid food item selected. Please try again.\n");
            continue;
        }

        printf("\n\t\t\t\t\t\t\tEnter quantity: ");
        scanf("%d", &quantity);
        if (quantity <= 0) {
            printf("\n\t\t\t\t\t\t\tQuantity must be greater than zero. Please try again.\n");
            continue;
        }
        printf("\n\t\t\t\t\t\t\tEnter your full name (First Last): ");
        scanf(" %[^\n]%*c", customer_name);
        printf("\n\t\t\t\t\t\t\tEnter your ID: ");
        scanf("%s", customer_id);

        struct order* neworder = (struct order*)malloc(sizeof(struct order));
        neworder->item = menu_item;
        neworder->quantity = quantity;
        strcpy(neworder->customer_name, customer_name);
        strcpy(neworder->customer_id, customer_id);
        neworder->next = head_order;
        head_order = neworder;

        total_sales += menu_item->price * quantity;
            saveTotalSalesToFile();
       
        printf("\n\t\t\t\t\t\t\tOrder placed successfully!\n");
         saveOrdersToFile();
        printf("\n\t\t\t\t\t\t\tDo you want to add another item? (y/n): ");
        scanf(" %c", &add_more);

    } while (add_more == 'y' || add_more == 'Y');
}

void deleteorder() {
    if (head_order == NULL) {
        printf("\n\t\t\t\t\t\t\tNo orders to delete.\n");
        return;
    }
    int num;
    printf("\n\t\t\t\t\t\t\tEnter serial number to delete orders: ");
    scanf("%d", &num);

    struct order* temp = head_order, *prev = NULL;

    while (temp != NULL && temp->item->data != num) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("\n\t\t\t\t\t\t\tOrder not found!\n");
        return;
    }
    if (prev == NULL) {
        head_order = temp->next;
    } else {
        prev->next = temp->next;
    }
    total_sales -= temp->item->price * temp->quantity;

    free(temp);
        saveTotalSalesToFile();
    printf("\n\t\t\t\t\t\t\tOrder deleted successfully!\n");
}
void displaybill() {
    float total = 0;
    struct order* temp = head_order;
    printf("\n\n\t\t\t\t\t\t\t----------Bill:----------\n");
    while (temp != NULL) {
        float item_total = temp->item->price * temp->quantity;
        printf("\n\t\t\t\t\t\t\tCustomer  name:\t%s,\n\n\t\t\t\t\t\t\tcustomer ID:\t %s\n",temp->customer_name, temp->customer_id);
        printf("\n\n\t\t\t\t\t\t\t%s---------- x %d ---------- %.2f \n",temp->item->foodname, temp->quantity,item_total); 
        total += item_total;
        temp = temp->next;
    }
    printf("\n\n\t\t\t\t\t\t\tTotal:\t\t%.2f //-\n", total);
}
void freemenu() {
    struct menuitem* temp;
    while (head_menu != NULL) {
        temp = head_menu;
        head_menu = head_menu->next;
        free(temp);
    }
}
void freeorders() {
    struct order* temp;
    while (head_order != NULL) {
        temp = head_order;
        head_order = head_order->next;
        free(temp);
    }
}
void displaytotalsales() {
    printf("\n\t\t\t\t\t\t\tTotal Sales: %.2f //-\n", total_sales);
}
int admin_up(const char* username, const char* password) {
    char input_username[20];
    char input_password[20];

    printf("\n\t\t\t\t\t\t\tEnter admin username: ");
    scanf("%s",input_username);
    printf("\n\t\t\t\t\t\t\tEnter admin password: ");
    scanf("%s",input_password);

   return strcmp(input_username, username) == 0 && strcmp(input_password, password) == 0;

}
void admin() {
    const char* admin_username = "admin"; 
    const char* admin_password = "password";
    if (!admin_up(admin_username, admin_password)) {
        printf("\n\t\t\t\t\t\t\tWrong password.\n");
        return;
    }
    int choice;
    while (1) {
        adminmenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1: displaymenu();
             break;
            case 2: addmenuitem();
             break;
            case 3: deletemenuitem();
             break;
            case 4: updatemenuitem(); 
            break;
            case 5: displaytotalsales();
             break;
            case 6: 
            return;
            default: printf("\n\t\t\t\t\t\t\tInvalid choice. Please try again.\n");
        }
    }
}
void customer() {
    int choice;
    while (1) {
        customermenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1: displaymenu();
             break;
            case 2: addorder();
             break;
            case 3: displayorders();
             break;
            case 4: deleteorder();
             break;
            case 5: displaybill();
             break;
            case 6: 
            return;
            default: printf("\n\t\t\t\t\t\t\tInvalid choice. Please try again.\n");
             break;
        }
    }
}
void mainmenu() 
{
    printf("\n                                 **************************************************************************\n");
    printf("                                                     WELCOME TO RESTAURANT MANAGEMENT SYSTEM\n");
    printf("                                   **************************************************************************\n\n\n");
    printf("\n\t\t\t\t\t\t\t1. ADMIN SECTION--> \n");
    printf("\n\t\t\t\t\t\t\t2. CUSTOMER SECTION--> \n");
    printf("\n\t\t\t\t\t\t\t3. Exit--> \n\n");
    printf("\n\t\t\t\t\t\t\tEnter Your Choice --->");
}
void adminmenu() {
        printf("\n                                 **************************************************************************\n");
    printf("                                                                WELCOME TO ADMIN MENU\n");
    printf("                                       **************************************************************************\n\n\n");
    printf("\t\t\t\t\t\t\t1. Display Menu\n");
    printf("\t\t\t\t\t\t\t2. Add Menu Item\n");
    printf("\t\t\t\t\t\t\t3. Delete Menu Item\n");
    printf("\t\t\t\t\t\t\t4. Update Menu Item\n");
    printf("\t\t\t\t\t\t\t5. Display Total Sales\n");
    printf("\t\t\t\t\t\t\t6. Back to Main Menu\n");
    printf("\t\t\t\t\t\t\tEnter Your Choice---> ");
}
void customermenu() {
        printf("\n                                 **************************************************************************\n");
    printf("                                                                WELCOME TO CUSTOMER MENU\n");
    printf("                                       **************************************************************************\n\n\n");
    printf("\t\t\t\t\t\t\t1. View Menu\n");
    printf("\t\t\t\t\t\t\t2. Place an Order\n");
    printf("\t\t\t\t\t\t\t3. View Ordered Items\n");
    printf("\t\t\t\t\t\t\t4. Delete an Item from Order\n");
    printf("\t\t\t\t\t\t\t5. Display Final Bill\n");
    printf("\t\t\t\t\t\t\t6. Back to Main Menu\n");
    printf("\t\t\t\t\t\t\tEnter Your Choice---> ");
}
