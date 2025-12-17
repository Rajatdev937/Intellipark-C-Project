#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
       
#define  CONFIG_FILE "config.txt"
#define  VEHICLE_FILE "vehicles.txt"
#define  RATE_FILE "rate.txt"
#define  PASS_MAX 32
      
//Global structure and varibales
typedef  struct{
char  adminPass[PASS_MAX];
int  totalSlots;
}  Config;
typedef  struct{
int  isOccupied;
char  vehicleNum[20];
int  type;
}  Slot;

typedef struct {

 char vehicleNum[20];
 int type;
 int slotIndex;
 long long entryTime;
 
} Vehicle;

Config cfg;
Slot *slots = NULL;
Vehicle *vehicles = NULL;
int vehicleCount = 0;
int rates[6]={0,5,10,15,20,30};

int get_int() {
char input[64];
while (1) {
if (!fgets(input, sizeof(input), stdin)) {
 printf("Input error! Try again.\n");
 continue;
 }

int i = 0;
while (input[i] == ' ' || input[i] == '\t') i++;

if (input[i] == '\n' || input[i] == '\0') {
printf("Empty input! Enter a number: ");
continue;
}

int valid = 1;
for (int j = i; input[j] != '\n' && input[j] != '\0'; j++) {
if (input[j] < '0' || input[j] > '9') {
valid = 0;
break;
 }
        }

if (!valid) {
printf("Invalid input! Use digits only: ");
continue;
}
return atoi(&input[i]);
    }
}


int get_choice(int min, int max) {
char input[64];
while (1) {
printf("Enter your choice (%d-%d): ", min, max);
if (!fgets(input, sizeof(input), stdin)) {
printf("Input error. Try again.\n");
continue;
}

int i = 0;
while(input[i] ==' '||input[i] =='\t') i++;

if(input[i] == '\n'||input[i]=='\0'){
printf("Empty input! Please enter a number.\n");
continue;
}

int ok=1;
for (int j=i;input[j] != '\n' && input[j] != '\0'; j++) {
if (input[j]<'0'||input[j] >'9') {
ok = 0;
break;
}
 }
if (!ok) {
printf("Invalid input!Use digits only.\n");
continue;
}

int num = atoi(&input[i]);
 if (num<min || num>max) {
 printf("Out of range! Enter %d-%d.\n", min, max);
 continue;
 }
return num;
 }
}
void fancy_intro() {
    printf("\n=============================================================\n");
    printf("             INTELLIPARK PARKING MANAGEMENT SYSTEM\n");        
    printf("  --------------------------------------------------------------\n");
    printf("           Name    : Rajat Negi\n");  
    printf("           Batch   : 1st Year\n");
    printf("           Year    : 2025\n");
    printf("  -------------------------------------------------------------\n");
    printf("                  Press ENTER to start program\n");
    printf("  =============================================================\n");

char inp[10];
    while (1) {
    fgets(inp, sizeof(inp), stdin);
    if (inp[0] == '\n') {
    break;
}
 printf("Invalid input! Please press ONLY ENTER to continue:\n");
}
}


void print_time(long long t) {
time_t tt = (time_t)t;
    struct tm *tm_info = localtime(&tt);
    printf("%02d-%02d-%04d %02d:%02d",
        tm_info->tm_mday,
        tm_info->tm_mon + 1,
        tm_info->tm_year + 1900,
        tm_info->tm_hour,
        tm_info->tm_min);
}

//Config and rate

int save_config() {
FILE *fp = fopen(CONFIG_FILE, "w");
if (!fp) return 0;
fprintf(fp, "%s\n",cfg.adminPass);
fprintf(fp, "%d\n",cfg.totalSlots);
fclose(fp);
return 1;
}

int load_config() {
FILE *fp = fopen(CONFIG_FILE,"r");
if (!fp) return 0;
fgets(cfg.adminPass, PASS_MAX, fp);
cfg.adminPass[strcspn(cfg.adminPass, "\n")] = 0;
fscanf(fp, "%d", &cfg.totalSlots);
fclose(fp);
return 1;
}

int save_rate() {
FILE *fp = fopen(RATE_FILE, "w");
if (!fp) return 0;
for (int i=1;i<=5;i++)
fprintf(fp, "%d\n", rates[i]);
fclose(fp);
return 1;
}

int load_rate() {
FILE *fp = fopen(RATE_FILE, "r");
if(!fp) {
save_rate();
return 0;
}
for (int i=1;i<=5;i++)
fscanf(fp,"%d",&rates[i]);
fclose(fp);
return 1;
}

//Memory for slot

void allocate_slots(int n) {
slots = (Slot*)malloc(n * sizeof(Slot));
if (!slots) {
printf("Memory allocation failed!\n");
exit(1);
}
for(int i=0;i<n;i++) {
slots[i].isOccupied = 0;
strcpy(slots[i].vehicleNum,"");
slots[i].type = 0;
    }
}

// First Time Setup

void initial_setup() {
printf("~~~~ FIRST TIME SETUP ~~~~\n");
printf("Create Admin Password: ");
fgets(cfg.adminPass, PASS_MAX, stdin);
cfg.adminPass[strcspn(cfg.adminPass, "\n")] = 0;
if(strlen(cfg.adminPass) == 0)
strcpy(cfg.adminPass, "admin");

printf("Enter number of parking slots: ");
cfg.totalSlots = get_int();
while (cfg.totalSlots <= 0) {
    printf("Invalid! Slots must be > 0. Enter again: ");
    cfg.totalSlots = get_int();
}


save_config();
save_rate();

printf("\nSetup Complete! Press ENTER to continue...\n");
getchar();
}

//Admin Login


int admin_login() {
char input[PASS_MAX];

while (1) {
printf("Enter Admin Password: ");
fgets(input, PASS_MAX, stdin);
input[strcspn(input, "\n")] = 0;

if (strcmp(input, cfg.adminPass) == 0) {
printf("Login Successful!\n");
return 1;
}
printf("\nWrong Password!\n");
printf("1. Re-enter Password\n");
printf("2. Back to Main Menu\n");
int ch = get_choice(1, 2);

if (ch == 2)
return 0; // back to main menu
    }
}

void change_admin_password() {
char newPass[PASS_MAX], confirm[PASS_MAX];
printf("New Password: ");
fgets(newPass, PASS_MAX, stdin);
newPass[strcspn(newPass, "\n")] = 0;

printf("Confirm Password: ");
fgets(confirm, PASS_MAX, stdin);
confirm[strcspn(confirm, "\n")] = 0;

if (strcmp(newPass, confirm) != 0) {
printf("Passwords do not match!\n");
return;
}
strcpy(cfg.adminPass, newPass);
save_config();
printf("Password changed!\n");
}

//Vehicle File 
void save_vehicles() {
    FILE *fp = fopen(VEHICLE_FILE, "w");
    if (!fp) return;
    fprintf(fp, "%d\n", vehicleCount);
    for (int i = 0; i < vehicleCount; i++) {
        fprintf(fp, "%s %d %d %lld\n",
            vehicles[i].vehicleNum,
            vehicles[i].type,
            vehicles[i].slotIndex,
            vehicles[i].entryTime);
    }
    fclose(fp);
}

void load_vehicles() {
    FILE *fp = fopen(VEHICLE_FILE, "r");
    if (!fp) {
        vehicleCount = 0;
        vehicles = NULL;
        return;
    }

    fscanf(fp, "%d", &vehicleCount);
    if (vehicleCount <= 0) {
        vehicleCount = 0;
        vehicles = NULL;
        fclose(fp);
        return;
    }

    vehicles = (Vehicle*)malloc(vehicleCount * sizeof(Vehicle));
    if (!vehicles) {
        printf("Memory allocation failed!\n");
        fclose(fp);
        exit(1);
    }

    for (int i = 0; i < vehicleCount; i++) {
        fscanf(fp, "%s %d %d %lld",
            vehicles[i].vehicleNum,
            &vehicles[i].type,
            &vehicles[i].slotIndex,
            &vehicles[i].entryTime);
    }
    fclose(fp);

    for (int i = 0; i < cfg.totalSlots; i++) {
        slots[i].isOccupied = 0;
        strcpy(slots[i].vehicleNum, "");
        slots[i].type = 0;
    }

    for (int i = 0; i < vehicleCount; i++) {
        int s = vehicles[i].slotIndex;
        if (s >= 0 && s < cfg.totalSlots) {
            slots[s].isOccupied = 1;
            strcpy(slots[s].vehicleNum, vehicles[i].vehicleNum);
            slots[s].type = vehicles[i].type;
        }
    }
}

//Helper
int find_vehicle_pos(const char *vnum) {
    for (int i = 0; i < vehicleCount; i++)
        if (strcmp(vehicles[i].vehicleNum, vnum) == 0)
            return i;
    return -1;
}

int find_empty_slot() {
    for (int i = 0; i < cfg.totalSlots; i++)
        if (!slots[i].isOccupied) return i;
    return -1;
}

int get_vehicle_type() {
    printf("1. Cycle\n2. Two Wheeler\n3. Three Wheeler\n4. Car\n5. Heavy\n");
    printf("Choose vehicle type: ");
    return get_choice(1,5);
}

char* get_type_name(int t) {
    switch (t) {
        case 1: return "Cycle";
        case 2: return "Two Wheeler";
        case 3: return "Three Wheeler";
        case 4: return "Car";
        case 5: return "Heavy";
        default: return "Unknown";
    }
}

//Park Vehicle
void park_vehicle() {
    char vnum[20];
    printf("Enter Vehicle Number: ");
    fgets(vnum, sizeof(vnum), stdin);
    vnum[strcspn(vnum, "\n")] = 0;

    if (strlen(vnum) == 0) {
        printf("Vehicle number cannot be empty!\n");
        return;
    }
    if (find_vehicle_pos(vnum) != -1) {
        printf("Vehicle already parked!\n");
        return;
    }

    int type = get_vehicle_type();
    int slot = find_empty_slot();
    if (slot == -1) {
        printf("Parking Full!\n");
        return;
    }

    vehicles = (Vehicle*)realloc(vehicles, (vehicleCount + 1) * sizeof(Vehicle));
    if (!vehicles) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    strcpy(vehicles[vehicleCount].vehicleNum, vnum);
    vehicles[vehicleCount].type = type;
    vehicles[vehicleCount].slotIndex = slot;
    vehicles[vehicleCount].entryTime = (long long)time(NULL);

    slots[slot].isOccupied = 1;
    strcpy(slots[slot].vehicleNum, vnum);
    slots[slot].type = type;

    vehicleCount++;
    save_vehicles();

    printf("Vehicle Parked at Slot %d\n", slot + 1);
}

//Exit Vehicle
void remove_vehicle_from_array(int pos) {
for (int i = pos; i < vehicleCount - 1; i++)
vehicles[i] = vehicles[i + 1];

vehicleCount--;

if (vehicleCount > 0) {
vehicles = (Vehicle*)realloc(vehicles, vehicleCount * sizeof(Vehicle));
} else {
free(vehicles);
vehicles = NULL;
    }
}

void exit_vehicle() {
char vnum[20];
    printf("Vehicle Number: ");
    fgets(vnum, sizeof(vnum), stdin);
    vnum[strcspn(vnum, "\n")] = 0;

    if (strlen(vnum) == 0) {
        printf("Vehicle number cannot be empty!\n");
        return;
    }

    int vpos = find_vehicle_pos(vnum);
    if (vpos == -1) {
        printf("Vehicle Not Found!\n");
        return;
    }

    int slot = vehicles[vpos].slotIndex;
    long long exitTime = time(NULL);
    long long parkedSeconds = exitTime - vehicles[vpos].entryTime;

    printf("\n------ BILL ------\n");
    printf("Vehicle: %s (%s)\n", vnum, get_type_name(vehicles[vpos].type));

    printf("Entry Time: ");
    print_time(vehicles[vpos].entryTime);
    printf("\nExit Time : ");
    print_time(exitTime);
    printf("\n");

    long mins = parkedSeconds / 60;
    long hours = mins / 60;
    long rem = mins % 60;

    if (hours < 1) hours = 1;

    int rate = rates[vehicles[vpos].type];
    int fee = hours * rate;

    printf("Parked For: %ld hours %ld minutes\n", hours, rem);
    printf("Rate      : Rs %d/hour\n", rate);
    printf("Total Fee : Rs %d\n", fee);
    printf("------------------\n");

    slots[slot].isOccupied = 0;
    strcpy(slots[slot].vehicleNum, "");
    slots[slot].type = 0;

    remove_vehicle_from_array(vpos);
    save_vehicles();

    printf("Vehicle Exited. Slot %d Freed.\n", slot+1);
}

//Status
void show_status() {
printf("\n------ PARKING STATUS ------\n");
int occ = 0;
for (int i = 0; i < cfg.totalSlots; i++)
if (slots[i].isOccupied)
occ++;
printf("Total Slots: %d\n", cfg.totalSlots);
 printf("Occupied   : %d\n", occ);
printf("Free : %d\n\n", cfg.totalSlots - occ);

for (int i = 0; i < cfg.totalSlots; i++) {
printf("Slot %2d: ", i+1);
if (slots[i].isOccupied)
printf("%s (%s)\n", slots[i].vehicleNum, get_type_name(slots[i].type));
else
 printf("Empty\n");
    }
}

//Delete All Data
void delete_all() {
for (int i = 0; i < cfg.totalSlots; i++) {
slots[i].isOccupied = 0;
strcpy(slots[i].vehicleNum, "");
slots[i].type = 0;
    }

vehicleCount = 0;
if (vehicles) {
free(vehicles);
 vehicles = NULL;
    }

save_vehicles();
printf("All data cleared!\n");
}

//Change Rate
void admin_change_rates() {
while (1) {
printf("\n-- Change Rates --\n");
 printf("1. Cycle (%d Rs/hour)\n",       rates[1]);
 printf("2. Two Wheeler (%d Rs/hour)\n",  rates[2]);
 printf("3. Three Wheeler (%d Rs/hour)\n",rates[3]);
  printf("4. Car (%d Rs/hour)\n",         rates[4]);
 printf("5. Heavy (%d Rs/hour)\n",        rates[5]);
printf("0. Back\n");

 int t = get_choice(0, 5);
if (t == 0) break;

        
printf("New Rate: ");
int nr = get_int();
while (nr <= 0) {
printf("Enter positive integer: ");
nr = get_int();
}

rates[t] = nr;
 save_rate();
    }
}

//User Mode 
void user_mode() {
while(1){
printf("\n-- USER MODE --\n");
printf("1. Park Vehicle\n");
printf("2. Exit Vehicle\n");
printf("3. Status\n");
printf("4. Rates\n");
printf("5. Back\n");

int ch = get_choice(1,5);
if (ch == 1) park_vehicle();
else if (ch == 2) exit_vehicle();
else if (ch == 3) show_status();
else if (ch == 4) {
printf("Rates:\n");
for (int i = 1; i <= 5; i++)
printf("%d. %s : %d Rs/hour\n",i, get_type_name(i), rates[i]);
}
else 
return;
    }
}

//Admin Mode
void admin_mode() {
if (!admin_login()) return;
while (1) {
printf("\n-- ADMIN MODE --\n");
printf("1.Status\n");
printf("2.Change Password\n");
printf("3.Delete All\n");
printf("4.Change Rates\n");
printf("5.Back\n");

int ch = get_choice(1,5);
if (ch == 1)show_status();
else if (ch == 2)change_admin_password();
else if (ch == 3)delete_all();
else if (ch == 4) admin_change_rates();
else return;
    }
}

//Main

int main() {
fancy_intro();
if (!load_config())
initial_setup();
load_rate();
allocate_slots(cfg.totalSlots);
load_vehicles();

while (1) {
printf("\n===== MAIN MENU =====\n");
printf("1.user Mode\n");
printf("2.Admin Mode\n");
printf("3.Exit\n");

int ch = get_choice(1,3);

if (ch == 1) user_mode();
else if (ch == 2) admin_mode();
else {
printf("Goodbye!\n");
break;
}
    }
return 0;
}
