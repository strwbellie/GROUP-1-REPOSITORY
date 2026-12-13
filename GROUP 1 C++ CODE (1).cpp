#include <iostream>
#include <string>
using namespace std;

const int MAX = 50;

// --- Required 1: Arrays (5 Smart City Modules) ---
// Module 1: Road & Transportation
int roadID[MAX] = {101, 102, 103};
string roadName[MAX] = {"EDSA", "Espana", "C5"};
string roadLoc[MAX] = {"Quezon City", "Manila", "Taguig"};
int roadTraffic[MAX] = {9, 6, 8};
string roadStatus[MAX] = {"Active", "Under Repair", "Active"};
int roadCount = 3;

// Module 2: Public Facility
int facID[MAX] = {201, 202};
string facName[MAX] = {"City Hospital", "Central School"};
string facType[MAX] = {"Hospital", "School"};
string facLoc[MAX] = {"District A", "District B"};
int facCap[MAX] = {500, 1000};
string facStatus[MAX] = {"Operational", "Operational"};
int facCount = 2;

// Module 3: Emergency Service
int emID[MAX] = {301, 302};
string emType[MAX] = {"Ambulance", "Fire Station"};
string emLoc[MAX] = {"District A", "District C"};
string emAvail[MAX] = {"Available", "Available"};
string emStatus[MAX] = {"Standby", "Dispatched"};
int emCount = 2;

// Module 4: Utility Monitoring
int utID[MAX] = {401, 402};
string utType[MAX] = {"Water", "Electricity"};
string utArea[MAX] = {"District A", "District B"};
string utStatus[MAX] = {"Normal", "High Load"};
int utUsage[MAX] = {70, 88};
int utCount = 2;
// Module 5: Citizen Service Requests
int reqID[MAX] = {501, 502, 503};
string reqCitizen[MAX] = {"Juan Dela Cruz", "Maria Santos", "Pedro Reyes"};
string reqCat[MAX] = {"Road", "Water", "Electricity"};
string reqLoc[MAX] = {"Espana", "District A", "District B"};
string reqPrio[MAX] = {"High", "Medium", "Low"};
string reqStatus[MAX] = {"Pending", "In Progress", "Resolved"};
int reqCount = 3;

// Helper for safe integer input
int readInt(string msg) {
   int x;
   while (true) {
      cout << msg;
      cin >> x;
      if (!cin.fail()) {
          cin.ignore(1000, '\n');
          return x;
      }
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Invalid input. Enter a valid number.\n";
   }
}

// Number that must be from low to high
int readRange(string msg, int low, int high) {
   int x = readInt(msg);
   while (x < low || x > high) {
      cout << "Enter a number from " << low << " to " << high << " only.\n";
      x = readInt(msg);
   }
   return x;
}

// Text that must not be blank
string readText(string msg) {
   string s;
   cout << msg;
   getline(cin, s);
   while (s == "") {
      cout << "This field cannot be empty.\n";
      cout << msg;
      getline(cin, s);
   }
   return s;
}

// ID that is not yet used (skip = index being updated, -1 if adding)
int readNewID(int ids[], int count, string msg, int skip) {
   while (true) {
      int id = readInt(msg);
      bool used = false;
      for (int i = 0; i < count; i++) {
         if (ids[i] == id && i != skip) used = true;
      }
      if (!used) return id;
      cout << "That ID already exists.\n";
   }
}

// Required 1: Arrays (Traversal, Insertion, Updating, Deletion, Searching)
void req1_traverseRoads() {
   if (roadCount == 0) {
       cout << "No road records available.\n";
       return;
   }
   cout << "\n--- Road Records (Traversal) ---\n";
   for (int i = 0; i < roadCount; i++) {
       cout << i + 1 << ". [ID: " << roadID[i] << "] " << roadName[i]
          << " | Loc: " << roadLoc[i]
          << " | Traffic: " << roadTraffic[i]
          << " | Status: " << roadStatus[i] << "\n";
   }
}

void req1_insertRoad() {
  if (roadCount >= MAX) {
      cout << "Road array is full.\n";
      return;
    }
    roadID[roadCount] = readNewID(roadID, roadCount, "Enter Road ID: ", -1);
    roadName[roadCount] = readText("Enter Road Name: ");
    roadLoc[roadCount] = readText("Enter Location: ");
    roadTraffic[roadCount] = readRange("Enter Traffic Level (1-10): ", 1, 10);
    roadStatus[roadCount] = readText("Enter Status (Active/Under Repair): ");
    roadCount++;
    cout << "Road inserted.\n";
}

void req1_updateRoad() {
  req1_traverseRoads();
  int num = readInt("Enter road number to update: ");
  int idx = num - 1;
  if (idx < 0 || idx >= roadCount) {
      cout << "Invalid road number.\n";
      return;
  }
  roadID[idx] = readNewID(roadID, roadCount, "Enter new Road ID: ", idx);
  roadName[idx] = readText("Enter new Road Name: ");
  roadLoc[idx] = readText("Enter new Location: ");
  roadTraffic[idx] = readRange("Enter new Traffic Level (1-10): ", 1, 10);
  roadStatus[idx] = readText("Enter new Status: ");
  cout << "Road updated.\n";
}

void req1_deleteRoad() {
  req1_traverseRoads();
  int num = readInt("Enter road number to delete: ");
  int idx = num - 1;
  if (idx < 0 || idx >= roadCount) {
      cout << "Invalid road number.\n";
      return;
  }
  for (int i = idx; i < roadCount - 1; i++) {
      roadID[i] = roadID[i + 1];
      roadName[i] = roadName[i + 1];
      roadLoc[i] = roadLoc[i + 1];
      roadTraffic[i] = roadTraffic[i + 1];
      roadStatus[i] = roadStatus[i + 1];
    }
    roadCount--;
    cout << "Road deleted.\n";
}

void req1_searchRoad() {
  string target;
  cout << "Enter road name to search: ";
  getline(cin, target);
  for (int i = 0; i < roadCount; i++) {
     if (roadName[i] == target) {
         cout << "Found at #" << i + 1 << ": [ID: " << roadID[i] << "] "
             << roadName[i] << " | Traffic: " << roadTraffic[i]
             << " | Status: " << roadStatus[i] << "\n";
         return;
     }
  }
  cout << "Road not found.\n";
}

// --- Required 2: Pointers (Address & Dereferencing) ---
void req2_updateTrafficPointer() {
    req1_traverseRoads();
    int num = readInt("Enter road number to update traffic via pointer: ");
    int idx = num - 1;
    if (idx < 0 || idx >= roadCount) {
        cout << "Invalid road number.\n";
        return;
    }

    int* ptr = &roadTraffic[idx];
    cout << "Address of roadTraffic[" << idx << "]: " << ptr << "\n";
    cout << "Current value via dereferencing (*ptr): " << *ptr << "\n";
    *ptr = readRange("Enter new traffic level (1-10): ", 1, 10);
    cout << "New value via dereferencing (*ptr): " << *ptr << "\n";
}

// --- Required 3: Dynamic Memory (new[], delete[], nullptr) ---
void req3_dynamicTrafficData() {
    int size = readInt("Enter number of traffic sensors: ");
    if (size <= 0) {
        cout << "Size must be greater than 0.\n";
        return;
    }

    int* trafficData = new int[size];
    int total = 0;

    for (int i = 0; i < size; i++) {
       trafficData[i] = readInt("Enter count for sensor " + to_string(i + 1) + ": ");
       total += trafficData[i];
    }

    cout << "Total traffic readings: " << total << "\n";
    cout << "Average traffic reading: " << (double)total / size << "\n";

    delete[] trafficData;
    trafficData = nullptr;
    cout << "Dynamic memory released and pointer set to nullptr.\n";
}

void swapRoadRecords(int i, int j) {
  int tID = roadID[i]; roadID[i] = roadID[j]; roadID[j] = tID;
  string tName = roadName[i]; roadName[i] = roadName[j]; roadName[j] = tName;
  string tLoc = roadLoc[i]; roadLoc[i] = roadLoc[j]; roadLoc[j] = tLoc;
  int tTr = roadTraffic[i]; roadTraffic[i] = roadTraffic[j]; roadTraffic[j] = tTr;
  string tSt = roadStatus[i]; roadStatus[i] = roadStatus[j]; roadStatus[j] = tSt;
}

// --- Required 4: Searching (Linear Search & Binary Search) ---
void req4_linearSearch() {
    string key;
    cout << "Enter Road Name (Linear Search): ";
    getline(cin, key);
    for (int i = 0; i < roadCount; i++) {
       if (roadName[i] == key) {
           cout << "Found at index " << i << ": [ID: " << roadID[i] << "] "
               << roadName[i] << " | Status: " << roadStatus[i] << "\n";
           return;
       }
    }
    cout << "Record not found.\n";
}

// --- Required 5: Sorting (Bubble Sort) ---
void req5_sortByID() {
    for (int i = 0; i < roadCount - 1; i++) {
       for (int j = 0; j < roadCount - i - 1; j++) {
          if (roadID[j] > roadID[j + 1]) {
              swapRoadRecords(j, j + 1);
          }
       }
    }
    cout << "Roads sorted by ID (Bubble Sort).\n";
    req1_traverseRoads();
}

void req5_sortByName() {
  for (int i = 0; i < roadCount - 1; i++) {
     for (int j = 0; j < roadCount - i - 1; j++) {
        if (roadName[j] > roadName[j + 1]) {
            swapRoadRecords(j, j + 1);
        }
     }
  }
  cout << "Roads sorted by Name (Bubble Sort).\n";
  req1_traverseRoads();
}

void req5_sortByStatus() {
  for (int i = 0; i < roadCount - 1; i++) {
     for (int j = 0; j < roadCount - i - 1; j++) {
        if (roadStatus[j] > roadStatus[j + 1]) {
            swapRoadRecords(j, j + 1);
        }
     }
  }
  cout << "Roads sorted by Status (Bubble Sort).\n";
  req1_traverseRoads();
}

void req4_binarySearch() {
  if (roadCount == 0) {
      cout << "No road records to search.\n";
      return;
  }
  req5_sortByID();
  int target = readInt("Enter Road ID (Binary Search): ");
  int left = 0, right = roadCount - 1;
    while (left <= right) {
      int mid = (left + right) / 2;
      if (roadID[mid] == target) {
          cout << "Found at index " << mid << ": " << roadName[mid]
              << " | Status: " << roadStatus[mid] << "\n";
          return;
      } else if (roadID[mid] < target) {
          left = mid + 1;
      } else {
          right = mid - 1;
      }
    }
    cout << "Road ID not found.\n";
}

// --- Required 6: Matrix (2D Array - District Connectivity) ---
char distLabels[4] = {'A', 'B', 'C', 'D'};
int roadMatrix[4][4] = {
    {0, 1, 1, 0},
    {1, 0, 1, 1},
    {1, 1, 0, 1},
    {0, 1, 1, 0}
};

void req6_displayMatrix() {
  cout << "\nCity Road Connectivity Matrix:\n";
  cout << " ";
  for (int j = 0; j < 4; j++) cout << distLabels[j] << " ";
  cout << "\n";

    for (int i = 0; i < 4; i++) {
       cout << distLabels[i] << " ";
       int connectedCount = 0;
       for (int j = 0; j < 4; j++) {
          cout << roadMatrix[i][j] << " ";
          if (roadMatrix[i][j] == 1) connectedCount++;
       }
       cout << "| Connected: " << connectedCount << "\n";
    }
}

// ==========================================
// #3. REQUIRED SMART CITY MODULES
// ==========================================
// Module 1 - Road & Transportation Management
void module1_roadAndTransportation() {
   int c;
   do {
      cout << "\n--- [1] Road & Transportation Management ---\n";
      cout << "[1] View Roads (Required 1: Traversal)\n";
      cout << "[2] Add Road (Required 1: Insertion)\n";
      cout << "[3] Update Road (Required 1: Updating)\n";
      cout << "[4] Delete Road (Required 1: Deletion)\n";
      cout << "[5] Search Road (Required 1: Searching)\n";
      cout << "[6] Update Traffic via Pointer (Required 2: Pointers)\n";
      cout << "[7] Dynamic Traffic Sensors (Required 3: Dynamic Memory)\n";
      cout << "[0] Back\n";
      c = readInt("Choice: ");

       if (c == 1) req1_traverseRoads();
       else if (c == 2) req1_insertRoad();
       else if (c == 3) req1_updateRoad();
       else if (c == 4) req1_deleteRoad();
       else if (c == 5) req1_searchRoad();
       else if (c == 6) req2_updateTrafficPointer();
       else if (c == 7) req3_dynamicTrafficData();
    } while (c != 0);
}

// Module 2 - Public Facility Management
void module2_publicFacility() {
   int c;
   do {
      cout << "\n--- [2] Public Facility Management ---\n";
      cout << "[1] View Facilities\n[2] Add Facility\n[3] Update Status\n[0] Back\n";
      c = readInt("Choice: ");

      if (c == 1) {
          for (int i = 0; i < facCount; i++) {
             cout << "[ID: " << facID[i] << "] " << facName[i]
                 << " (" << facType[i] << ") | " << facLoc[i]
                 << " | Cap: " << facCap[i] << " | " << facStatus[i] << "\n";
          }
      } else if (c == 2 && facCount < MAX) {
          facID[facCount] = readNewID(facID, facCount, "Facility ID: ", -1);
          facName[facCount] = readText("Name: ");
          facType[facCount] = readText("Type: ");
          facLoc[facCount] = readText("Location: ");
          facCap[facCount] = readInt("Capacity: ");
          facStatus[facCount] = readText("Status: ");
          facCount++;
          cout << "Facility added.\n";
       } else if (c == 2) {
          cout << "Facility array is full.\n";
      } else if (c == 3) {
          int id = readInt("Enter Facility ID: ");
          bool found = false;
          for (int i = 0; i < facCount; i++) {
             if (facID[i] == id) {
                 facStatus[i] = readText("New Status: ");
                 cout << "Facility updated.\n";
                 found = true;
                 break;
             }
          }
          if (!found) cout << "Facility not found.\n";
       }
    } while (c != 0);
}

// Module 3 - Emergency Service Management
void module3_emergencyService() {
   int c;
   do {
      cout << "\n--- [3] Emergency Service Management ---\n";
      cout << "[1] View Units\n[2] Add Unit\n[3] Update Status\n[0] Back\n";
      c = readInt("Choice: ");

      if (c == 1) {
          for (int i = 0; i < emCount; i++) {
             cout << "[ID: " << emID[i] << "] " << emType[i]
                  << " | " << emLoc[i] << " | " << emAvail[i]
                  << " | " << emStatus[i] << "\n";
          }
      } else if (c == 2 && emCount < MAX) {
          emID[emCount] = readNewID(emID, emCount, "Unit ID: ", -1);
          emType[emCount] = readText("Type: ");
          emLoc[emCount] = readText("Location: ");
          emAvail[emCount] = readText("Availability: ");
          emStatus[emCount] = readText("Response Status: ");
          emCount++;
          cout << "Unit added.\n";
      } else if (c == 2) {
          cout << "Unit array is full.\n";
      } else if (c == 3) {
          int id = readInt("Enter Unit ID: ");
          bool found = false;
          for (int i = 0; i < emCount; i++) {
             if (emID[i] == id) {
               emAvail[i] = readText("New Availability: ");
               emStatus[i] = readText("New Response Status: ");
               cout << "Unit updated.\n";
               found = true;
                 break;
           }
         }
         if (!found) cout << "Unit not found.\n";
       }
    } while (c != 0);
}

// Module 4 - Utility Monitoring
void module4_utilityMonitoring() {
   int c;
   do {
      cout << "\n--- [4] Utility Monitoring ---\n";
      cout << "[1] View Utilities\n[2] Add Utility\n[3] Update Status/Usage\n[0] Back\n";
      c = readInt("Choice: ");

      if (c == 1) {
          for (int i = 0; i < utCount; i++) {
             cout << "[ID: " << utID[i] << "] " << utType[i]
                  << " | Area: " << utArea[i] << " | Status: " << utStatus[i]
                  << " | Usage: " << utUsage[i] << "%\n";
          }
      } else if (c == 2 && utCount < MAX) {
          utID[utCount] = readNewID(utID, utCount, "Utility ID: ", -1);
          utType[utCount] = readText("Type: ");
          utArea[utCount] = readText("Area: ");
          utStatus[utCount] = readText("Status: ");
          utUsage[utCount] = readRange("Usage Level (0-100): ", 0, 100);
          utCount++;
          cout << "Utility added.\n";
      } else if (c == 2) {
          cout << "Utility array is full.\n";
      } else if (c == 3) {
          int id = readInt("Enter Utility ID: ");
          bool found = false;
          for (int i = 0; i < utCount; i++) {
             if (utID[i] == id) {
                 utStatus[i] = readText("New Status: ");
                 utUsage[i] = readRange("New Usage Level (0-100): ", 0, 100);
                 cout << "Utility updated.\n";
                 found = true;
                 break;
             }
          }
          if (!found) cout << "Utility not found.\n";
       }
    } while (c != 0);
}

// Module 5 - Citizen Service Requests
void module5_citizenServiceRequests() {
   int c;
   do {
      cout << "\n--- [5] Citizen Service Requests ---\n";
      cout << "[1] View Requests\n[2] Add Request\n[3] Update Status\n[0] Back\n";
      c = readInt("Choice: ");

       if (c == 1) {
           for (int i = 0; i < reqCount; i++) {
              cout << "[ID: " << reqID[i] << "] " << reqCitizen[i]
                   << " | " << reqCat[i] << " (" << reqLoc[i] << ")"
                   << " | Priority: " << reqPrio[i]
                   << " | Status: " << reqStatus[i] << "\n";
           }
       } else if (c == 2 && reqCount < MAX) {
           reqID[reqCount] = readNewID(reqID, reqCount, "Request ID: ", -1);
           reqCitizen[reqCount] = readText("Citizen Name: ");
           reqCat[reqCount] = readText("Category: ");
           reqLoc[reqCount] = readText("Location: ");
           reqPrio[reqCount] = readText("Priority (Low/Medium/High): ");
           reqStatus[reqCount] = "Pending";
           reqCount++;
           cout << "Request added.\n";
       } else if (c == 2) {
          cout << "Request array is full.\n";
      } else if (c == 3) {
           int id = readInt("Enter Request ID: ");
          bool found = false;
           for (int i = 0; i < reqCount; i++) {
              if (reqID[i] == id) {
                  reqStatus[i] = readText("New Status (Pending/In Progress/Resolved): ");
                  while (reqStatus[i] != "Pending" && reqStatus[i] != "In Progress" && reqStatus[i] != "Resolved") {
                      reqStatus[i] = readText("Type Pending, In Progress, or Resolved: ");
                  }
                  cout << "Request updated.\n";
                  found = true;
                 break;
              }
           }
           if (!found) cout << "Request not found.\n";
       }
    } while (c != 0);
}

// ==========================================
// #4. CITY STATISTICS
// ==========================================
void cityStatistics() {
   int highTraffic = 0;
   int pendingReq = 0;
   int resolvedReq = 0;

    for (int i = 0; i < roadCount; i++) {
       if (roadTraffic[i] >= 7) highTraffic++;
    }
    for (int i = 0; i < reqCount; i++) {
       if (reqStatus[i] == "Pending") pendingReq++;
       else if (reqStatus[i] == "Resolved") resolvedReq++;
    }

    cout << "\n=========================================\n";
    cout << "        CITY STATISTICS             \n";
    cout << "=========================================\n";
    cout << "Total Roads       : " << roadCount << "\n";
    cout << "High Traffic Roads : " << highTraffic << "\n";
    cout << "Public Facilities : " << facCount << "\n";
    cout << "Emergency Units : " << emCount << "\n";
    cout << "Pending Requests : " << pendingReq << "\n";
    cout << "Resolved Requests : " << resolvedReq << "\n";
    cout << "=========================================\n";

    req6_displayMatrix();
}

// ==========================================
// #5. SEARCH & SORT CENTER
// ==========================================
void searchAndSortCenter() {
   int c;
   do {
      cout << "\nSEARCH & SORT CENTER\n";
      cout << "[1] Linear Search\n";
      cout << "[2] Binary Search\n";
      cout << "[3] Sort by ID\n";
      cout << "[4] Sort by Name\n";
      cout << "[5] Sort by Status\n";
      cout << "[0] Back\n";
      c = readInt("Choice: ");
       if (c == 1) req4_linearSearch();
       else if (c == 2) req4_binarySearch();
       else if (c == 3) req5_sortByID();
       else if (c == 4) req5_sortByName();
       else if (c == 5) req5_sortByStatus();
    } while (c != 0);
}

// ==========================================
// [8] SYSTEM INFORMATION
// ==========================================
void systemInformation() {
    cout << "\n=========================================\n";
    cout << "       SYSTEM INFORMATION                \n";
    cout << "=========================================\n";
    cout << "System       : Smart City Infrastructure System\n";
    cout << "Language       : C++\n";
    cout << "Data Structures: Arrays, Pointers, Dynamic Array, 2D Matrix\n";
    cout << "Algorithms : Linear Search, Binary Search, Bubble Sort\n";
    cout << "=========================================\n";
}

// ==========================================
// #1. REQUIRED SYSTEM FEATURES - A. MAIN DASHBOARD
// ==========================================
void showMainDashboard() {
   cout << "\n=========================================\n";
   cout << " SMART CITY INFRASTRUCTURE SYSTEM \n";
   cout << "=========================================\n";
   cout << "[1] Road & Transportation Management\n";
   cout << "[2] Public Facility Management\n";
   cout << "[3] Emergency Service Management\n";
   cout << "[4] Utility Monitoring\n";
   cout << "[5] Citizen Service Requests\n";
   cout << "[6] City Statistics\n";
   cout << "[7] Search and Sort Records\n";
   cout << "[8] System Information\n";
   cout << "[0] Exit\n";
   cout << "=========================================\n";
}

int main() {
   int choice;
   do {
      showMainDashboard();
      choice = readInt("Enter your choice: ");

       switch (choice) {
         case 1: module1_roadAndTransportation(); break;
         case 2: module2_publicFacility(); break;
         case 3: module3_emergencyService(); break;
         case 4: module4_utilityMonitoring(); break;
         case 5: module5_citizenServiceRequests(); break;
         case 6: cityStatistics(); break;
         case 7: searchAndSortCenter(); break;
         case 8: systemInformation(); break;
         case 0: cout << "Exiting program...\n"; break;
         default: cout << "Invalid choice. Choose 0 to 8.\n"; break;
       }
    } while (choice != 0);

    return 0;
}

