#include<stdio.h>
#include<string.h>
#define MAX 50
struct Device{
    int id;
    char name[20];
    char type[20];
    int status; //0=trusted, 1=blocked
    int packetCount;
    int failedAttempts;
};
struct Device devices[MAX];
int deviceCount =0;

void addDevice();
void displayDevice();
void searchDevice();
void generatePacket();
void blockDevice();
void unblockDevice();
void saveDeviceToFile();
void loadFromFile();
void savelog(char *msg);

int main()
{
    int choice;
    loadFromFile();
    if (deviceCount==0)
    {
        devices[0]= (struct Device) {101, "Sensor", "Sensor", 0,0,0};
        devices[1]= (struct Device) {102, "Smart Light", "Light", 0,0,0};
        devices[2]= (struct Device) {103, "Smart Fan", "Fan", 0,0,0};
        deviceCount = 3;
        saveDeviceToFile();
    }
    while(1)
    {
        printf("\n==== IoT CyberSecurity & IDS ====\n");
        printf("1. Add Device\n");
        printf("2. Display All Devices\n");
        printf("3. Search Device\n");
        printf("4. Generate Packet\n");
        printf("5. Block Device\n");
        printf("6. Unblock Device\n");
        printf("7. Save & Exit\n");
        printf("Enter Choice:\n");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1: addDevice(); break;
            case 2: displayDevice(); break;
            case 3: searchDevice(); break;
            case 4: generatePacket(); break;
            case 5: blockDevice(); break;
            case 6: unblockDevice(); break;
            case 7: saveDeviceToFile();
            printf("Devices Saved. Program closed\n");
            return 0;
            default: printf("Invalid Choice\n");
        }
    }
}

void addDevice()
{
    int id;
    printf("Enter Device ID\n");
    scanf("%d", & id);
    for( int i=0; i< deviceCount; i++ )
    {
       if(devices[i].id == id)
       {
        printf("Error: ID already exists!\n");
        return;
       }
    }
    devices[deviceCount].id= id ;
    printf("Enter Device Name | Type :\n");
    scanf("%s %s", &devices[deviceCount].name, &devices[deviceCount].type);
    devices[deviceCount].status= 0;
    devices[deviceCount].packetCount=0;
    devices[deviceCount].failedAttempts=0;
    deviceCount++;
    saveDeviceToFile();
    printf("Device Added Successfully\n");
    savelog("New Device Registered\n");
}

void displayDevice()
{
    if (deviceCount==0)
    {
        printf("No Device.\n");
        return ;
    }
    for(int i=0; i< deviceCount; i++)
    {
        printf("ID: %d | Name: %s | Type: %s | Status: %s | Packets: %d | Failed: %d\n", devices[i].id, devices[i].name, devices[i].type, devices[i].status==0? "Trusted" : "Blocked", devices[i].packetCount, devices[i].failedAttempts);
    }
}

void searchDevice()
{
    int id;
    printf("Enter ID to search: ");
    scanf("%d", &id);
    for(int i=0; i< deviceCount; i++)
    {
        if( devices[i].id == id)
        {
            printf("Found: ID: %d | Name: %s | Type: %s | Status: %s\n", devices[i].id, devices[i].name, devices[i].type, devices[i].status==0? "Trusted" : "Blocked");
            return ;
    } 
        }
        printf("Device ID %d NOT FOUND.\n", id);
    }

    void generatePacket()
    {
        int id, value, key;
        printf("Enter Device ID: ");
        scanf("%d", &id);
        printf("Enter Packet Value (0-100): ");
        scanf("%d", &value);
        printf("Enter key (Correct 1234): ");
        scanf("%d", &key);
        for(int i=0; i< deviceCount; i++)
        {
            if(devices[i].id==id)
            {
                if(devices[i].status==1)
                {
                    printf("Blocked Device! Packet Rejected.\n");
                    return;
                }
                if (key != 1234)
                {
                    devices[i].failedAttempts++;
                    printf("Wrong Key! Failed: %d\n", devices[i].failedAttempts);
                    if (devices[i].failedAttempts >=3)
                    {
                        devices[i].status=1;
                        printf("Suspicious! Auto Blocked.\n");
                        savelog("Device auto-blocked.\n");
                    }
                    saveDeviceToFile();
                    return ;
                }
                if (value <0 || value> 100)
                {
                    printf("Invalid Packet! Rejected.\n");
                    return ;
                }
                devices[i].packetCount++;
                devices[i].failedAttempts=0;
                if( devices[i].packetCount > 5)
                {
                    printf("Suspicious! Too Many Messages.\n");
                    savelog("Too many packets.");
                }
                else{
                    printf("TRUSTED | PACKET ACCEPTED | Value: %d\n", value);
                }
                saveDeviceToFile();
                return;
            }
        }
        printf("UNKNOWN Device! Alert: UNAUTHORIZD DEVICE.\n");
        savelog("Unknown device tried to send packet.");
    }

    void blockDevice()
    {
        int id;
        printf("Enter ID to Block: ");
        scanf("%d", &id);
        for(int i=0; i< deviceCount; i++)
        {
            if(devices[i].id==id)
            {
                devices[i].status=1;
                printf("Device %d BLOCKED.\n", id);
                saveDeviceToFile();
                return ;
            }
        }
        printf("Device not Found.\n");
    }

    void unblockDevice()
    {
        int id;
        printf("Enter ID to unblock: ");
        scanf("%d", &id);
        for(int i=0; i<deviceCount; i++)
        {
            if(devices[i].id==id)
            {
                devices[i].status=0;
                devices[i].packetCount=0;
                devices[i].failedAttempts=0;
                printf("Device %d UNBLOCKED.\n", id);
                saveDeviceToFile();
                return;
            }
        }
        printf("Device not Found.\n");
    }

    void saveDeviceToFile()
    {
        FILE*fp= fopen("devices.txt", "w");
        if(fp==NULL) return;
        for(int i=0; i<deviceCount; i++)
        {
            fprintf(fp,"%d %s %s %d %d %d\n", devices[i].id, devices[i].name, devices[i].type, devices[i].status, devices[i].packetCount, devices[i].failedAttempts);
        }
        fclose(fp);
    }

    void loadFromFile()
    {
         FILE*fp= fopen("devices.txt", "r");
        if(fp==NULL) return;
        deviceCount=0;
          while (fscanf(fp,"%d %s %s %d %d %d\n", &devices[deviceCount].id, devices[deviceCount].name, devices[deviceCount].type, &devices[deviceCount].status, &devices[deviceCount].packetCount, &devices[deviceCount].failedAttempts) ==6){
            deviceCount++;
        }
        fclose(fp);
    }
    
    void savelog(char *msg)
    {
        FILE*fp= fopen("security_logs.txt", "a");
        if (fp==NULL) return ;
        fprintf(fp, "%s\n", msg);
        fclose(fp);
    }
    

