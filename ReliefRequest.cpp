#include <iostream>
#include <string>
#include <fstream>
#include <cstring>
#include <cstdio>
#include <exception>
#include <vector>
#include <algorithm>
#include <iterator>
#include <list>

using namespace std;

// Class Template
template <typename T>
class ReliefData
{
private:
    T data;

public:
    ReliefData(T value)
    {
        data = value;
    }

    void displayData()
    {
        cout << "\nStored Data: " << data;
    }
};

class InvalidQuantity : public exception
{
public:
    const char *what() const noexcept override
    {
        return "Quantity must be greater than zero!";
    }
};

struct ReliefRecord
{
    char requestID[10];
    char familyName[50];
    char areaName[50];

    int peopleAffected;

    char urgency[10];
    char requiredSupply[30];

    int quantity;

    char status[15];
};

class ReliefRequest
{
private:
    string requestID;
    string familyName;
    string areaName;
    int peopleAffected;
    string urgency;
    string requiredSupply;
    int quantity;
    string status;

    static int totalRequests;

public:
    inline string getRequestID() const
    {
        return requestID;
    }
    string getUrgency() const
    {
        return urgency;
    }

    ReliefRequest()
    {
        requestID = "";
        familyName = "";
        areaName = "";
        peopleAffected = 0;
        urgency = "Low";
        requiredSupply = "";
        quantity = 0;
        status = "Pending";
    }

    // Parameterized constructor
    ReliefRequest(string id, string family, string area,
                  int people, string level, string supply,
                  int qty, string requestStatus)
    {
        requestID = id;
        familyName = family;
        areaName = area;
        peopleAffected = people;
        urgency = level;
        requiredSupply = supply;
        quantity = qty;
        status = requestStatus;

        totalRequests++;
    }

    // Copy Constructor
    ReliefRequest(const ReliefRequest &obj)
    {
        requestID = obj.requestID;
        familyName = obj.familyName;
        areaName = obj.areaName;
        peopleAffected = obj.peopleAffected;
        urgency = obj.urgency;
        requiredSupply = obj.requiredSupply;
        quantity = obj.quantity;
        status = obj.status;

        totalRequests++;
    }

    // Destructor
    virtual ~ReliefRequest()
    {
    }

    bool isValid() const
    {
        return !requestID.empty() &&
               !familyName.empty() &&
               !areaName.empty() &&
               !requiredSupply.empty() &&
               peopleAffected > 0 &&
               quantity > 0;
    }

    void checkQuantity() const
    {
        if (quantity <= 0)
        {
            throw InvalidQuantity();
        }
    }

    bool hasDuplicateID(ReliefRequest requests[], int count) const
    {
        for (int i = 0; i < count; i++)
        {
            if (requestID == requests[i].requestID)
            {
                return true;
            }
        }

        return false;
    }

    bool isValidUrgency() const
    {
        return urgency == "Low" ||
               urgency == "Medium" ||
               urgency == "High";
    }

    void setStatus(string status)
    {
        this->status = status;
    }

    virtual void display() const
    {
        cout << "\nRequest ID: " << requestID;
        cout << "\nFamily Name: " << familyName;
        cout << "\nArea: " << areaName;
        cout << "\nPeople Affected: " << peopleAffected;
        cout << "\nUrgency: " << urgency;
        cout << "\nRequired Supply: " << requiredSupply;
        cout << "\nQuantity: " << quantity;
        cout << "\nStatus: " << status << '\n';
    }

    friend void showRequestSummary(const ReliefRequest &request);
    friend ostream &operator<<(ostream &out, const ReliefRequest &request);
    friend istream &operator>>(istream &in, ReliefRequest &request);
    friend bool operator==(const ReliefRequest &r1, const ReliefRequest &r2);
    friend bool operator<(const ReliefRequest &r1, const ReliefRequest &r2);
    friend int operator+(const ReliefRequest &r1, const ReliefRequest &r2);

    bool convertToRecord(ReliefRecord &record)
    {
        if (requestID.length() >= 10 ||
            familyName.length() >= 50 ||
            areaName.length() >= 50 ||
            urgency.length() >= 10 ||
            requiredSupply.length() >= 30 ||
            status.length() >= 15)
        {
            return false;
        }

        strcpy(record.requestID, requestID.c_str());
        strcpy(record.familyName, familyName.c_str());
        strcpy(record.areaName, areaName.c_str());

        record.peopleAffected = peopleAffected;

        strcpy(record.urgency, urgency.c_str());
        strcpy(record.requiredSupply, requiredSupply.c_str());

        record.quantity = quantity;

        strcpy(record.status, status.c_str());

        return true;
    }

    void convertFromRecord(const ReliefRecord &record)
    {
        requestID = record.requestID;
        familyName = record.familyName;
        areaName = record.areaName;

        peopleAffected = record.peopleAffected;

        urgency = record.urgency;
        requiredSupply = record.requiredSupply;

        quantity = record.quantity;

        status = record.status;
    }

    bool saveToFile()
    {
        ReliefRecord record;

        if (!convertToRecord(record))
        {
            cout << "Invalid record size.";
            return false;
        }

        fstream file;

        file.open("ReliefData.dat", ios::out | ios::app | ios::binary);

        if (!file)
        {
            cout << "File could not be opened.";
            return false;
        }

        if (!file.write((char *)&record, sizeof(record)))
        {
            file.close();
            cout << "\nFailed to save the record.";
            return false;
        }

        file.close();
        return true;
    }

    void loadFromFile(ReliefRequest requests[], int &requestCount)
    {
        ReliefRecord record;
        ReliefRequest temp;

        fstream file;

        file.open("ReliefData.dat", ios::in | ios::binary);

        if (!file)
        {
            cout << "\nNo existing data file found.";
            return;
        }

        while (file.read((char *)&record, sizeof(record)))
        {
            if (requestCount >= 50)
            {
                break;
            }

            temp.convertFromRecord(record);

            if (!temp.hasDuplicateID(requests, requestCount))
            {
                requests[requestCount] = temp;
                requestCount++;
            }
        }

        file.close();
    }

    bool searchByID(string id)
    {
        ReliefRecord record;
        ReliefRequest temp;

        fstream file;

        file.open("ReliefData.dat", ios::in | ios::binary);

        if (!file)
        {
            cout << "\nFile could not be opened.";
            return false;
        }

        file.seekg(0, ios::beg);

        while (file.read((char *)&record, sizeof(record)))
        {
            if (strcmp(record.requestID, id.c_str()) == 0)
            {
                temp.convertFromRecord(record);
                temp.display();

                file.close();
                return true;
            }
        }

        file.close();

        cout << "\nRequest not found.";
        return false;
    }

    bool updateStatus(string id, string newStatus)
    {
        if (newStatus != "Pending" &&
            newStatus != "In Progress" &&
            newStatus != "Delivered")
        {
            cout << "\nInvalid status.";
            return false;
        }

        ReliefRecord record;
        ReliefRequest temp;

        fstream file;

        file.open("ReliefData.dat", ios::in | ios::out | ios::binary);

        if (!file)
        {
            cout << "\nFile could not be opened.";
            return false;
        }

        int recordIndex = 0;

        while (file.read((char *)&record, sizeof(record)))
        {
            if (strcmp(record.requestID, id.c_str()) == 0)
            {
                temp.convertFromRecord(record);

                temp.setStatus(newStatus);

                if (!temp.convertToRecord(record))
                {
                    file.close();
                    return false;
                }

                file.seekp(recordIndex * sizeof(ReliefRecord), ios::beg);

                if (!file.write((char *)&record, sizeof(record)))
                {
                    file.close();
                    cout << "\nFailed to update the file.";
                    return false;
                }

                file.close();

                cout << "\nRequest status updated successfully.";
                return true;
            }

            recordIndex++;
        }

        file.close();

        cout << "\nRequest not found.";
        return false;
    }

    bool deleteRequest(string id)
    {
        ReliefRecord record;

        ifstream backupCheck("Backup.dat", ios::binary);

        if (backupCheck.is_open())
        {
            cout << "\nBackup.dat already exists. Please check it before continuing.";
            return false;
        }

        ofstream tempFile("Temp.dat", ios::binary);

        if (!tempFile)
        {
            cout << "\nTemporary file could not be created.";
            return false;
        }

        ifstream file("ReliefData.dat", ios::binary);

        if (!file)
        {
            cout << "\nData file could not be opened.";
            tempFile.close();
            remove("Temp.dat");
            return false;
        }

        bool found = false;

        while (file.read((char *)&record, sizeof(record)))
        {
            if (strcmp(record.requestID, id.c_str()) == 0)
            {
                found = true;
                continue;
            }

            if (!tempFile.write((char *)&record, sizeof(record)))
            {
                file.close();
                tempFile.close();
                remove("Temp.dat");
                cout << "\nFailed to write temporary file.";
                return false;
            }
        }

        file.close();
        tempFile.close();

        if (tempFile.fail())
        {
            remove("Temp.dat");
            cout << "\nError while writing temporary file.";
            return false;
        }

        if (!found)
        {
            remove("Temp.dat");
            cout << "\nRequest not found.";
            return false;
        }

        // Create a backup of the original file
        if (rename("ReliefData.dat", "Backup.dat") != 0)
        {
            cout << "\nFailed to create backup file.";
            remove("Temp.dat");
            return false;
        }

        // Replace the original file with the temporary file
        if (rename("Temp.dat", "ReliefData.dat") != 0)
        {
            cout << "\nFailed to replace the original file.";

            // Restore the original file
            rename("Backup.dat", "ReliefData.dat");

            remove("Temp.dat");
            return false;
        }

        // Delete backup after successful replacement
        if (remove("Backup.dat") != 0)
        {
            cout << "\nRequest deleted, but backup file could not be removed.";
        }

        cout << "\nRequest deleted successfully.";
        return true;
    }

    operator int() const
    {
        return peopleAffected;
    }
};

class FoodReliefRequest : public ReliefRequest
{
public:
    using ReliefRequest::ReliefRequest;

    void display() const override
    {
        cout << "\n--- Food Relief Request ---";
        ReliefRequest::display();
    }
};

class MedicalReliefRequest : public ReliefRequest
{
public:
    using ReliefRequest::ReliefRequest;

    void display() const override
    {
        cout << "\n--- Medical Relief Request ---";
        ReliefRequest::display();
    }
};

int ReliefRequest::totalRequests = 0;

ostream &operator<<(ostream &out, const ReliefRequest &request)
{
    out << "\nRequest ID: " << request.requestID;
    out << "\nFamily Name: " << request.familyName;
    out << "\nArea: " << request.areaName;
    out << "\nPeople Affected: " << request.peopleAffected;
    out << "\nUrgency: " << request.urgency;
    out << "\nRequired Supply: " << request.requiredSupply;
    out << "\nQuantity: " << request.quantity;
    out << "\nStatus: " << request.status;

    return out;
}

istream &operator>>(istream &in, ReliefRequest &request)
{
    cout << "Enter Request ID: ";
    in >> request.requestID;

    cout << "Enter Family Name: ";
    in.ignore();
    getline(in, request.familyName);

    cout << "Enter Area Name: ";
    getline(in, request.areaName);

    cout << "Enter People Affected: ";
    in >> request.peopleAffected;

    cout << "Enter Urgency: ";
    in >> request.urgency;

    cout << "Enter Required Supply: ";
    in.ignore();
    getline(in, request.requiredSupply);

    cout << "Enter Quantity: ";
    in >> request.quantity;

    request.status = "Pending";

    return in;
}

bool operator==(const ReliefRequest &r1, const ReliefRequest &r2)
{
    return r1.requestID == r2.requestID;
}

bool operator<(const ReliefRequest &r1, const ReliefRequest &r2)
{
    int priority1, priority2;

    if (r1.urgency == "Low")
        priority1 = 1;
    else if (r1.urgency == "Medium")
        priority1 = 2;
    else
        priority1 = 3;

    if (r2.urgency == "Low")
        priority2 = 1;
    else if (r2.urgency == "Medium")
        priority2 = 2;
    else
        priority2 = 3;

    return priority1 < priority2;
}

int operator+(const ReliefRequest &r1, const ReliefRequest &r2)
{
    return r1.quantity + r2.quantity;
}

// Function Template
template <typename T>
void displayValue(string label, T value)
{
    cout << "\n"
         << label << ": " << value;
}

void showRequestSummary(const ReliefRequest &request)
{
    cout << "\n===== REQUEST SUMMARY =====";

    displayValue("Request ID: ", request.requestID);
    displayValue("Family Name: ", request.familyName);
    displayValue("Urgency: ", request.urgency);
    displayValue("Status: ", request.status);

    cout << "\n===========================";
}

int main()
{

    ReliefData<string> familyData("Flood Affected Family");
    ReliefData<int> peopleData(25);

    familyData.displayData();
    peopleData.displayData();

    cout << "\nFlood Disaster Relief Coordinator\n";

    // Create an array to store relief requests
    ReliefRequest requests[50];
    int requestCount = 0;
    requests[0].loadFromFile(requests, requestCount);
    vector<ReliefRequest> reliefRequests;
    list<ReliefRequest> highPriorityRequests;

    for (int i = 0; i < requestCount; i++)
    {
        reliefRequests.push_back(requests[i]);

        if (requests[i].getUrgency() == "High")
        {
            highPriorityRequests.push_back(requests[i]);
        }
    }

    // Dynamic memory allocation and runtime polymorphism
    ReliefRequest *ptr = new FoodReliefRequest();

    ptr->display();

    delete ptr;

    int choice;

    do
    {
        // Main menu
        cout << "\nMAIN MENU";
        cout << "\n1. Add Relief Request";
        cout << "\n2. Display All Requests";
        cout << "\n3. Search Relief Request";
        cout << "\n4. Update Relief Request";
        cout << "\n5. Delete Request";
        cout << "\n6. Exit";
        cout << "\nEnter your choice: ";

        cin >> choice;

        if (choice == 1)
        {
            if (requestCount >= 50)
            {
                cout << "\nRequest storage is full.";
            }
            else
            {
                string id, family, area, level, supply, requestStatus;
                int people, qty;

                cout << "\nEnter Request ID: ";
                cin >> id;

                cout << "Enter Family Name: ";
                cin.ignore();
                getline(cin, family);

                cout << "Enter Area Name: ";
                getline(cin, area);

                cout << "Enter People Affected: ";
                cin >> people;

                cout << "Enter Urgency (Low/Medium/High): ";
                cin >> level;

                cout << "Enter Required Supply: ";
                cin.ignore();
                getline(cin, supply);

                cout << "Enter Quantity: ";
                cin >> qty;

                requestStatus = "Pending";

                ReliefRequest newRequest(
                    id, family, area, people, level, supply, qty, requestStatus);

                try
                {
                    // Check quantity using custom exception
                    newRequest.checkQuantity();

                    if (newRequest.isValid() && newRequest.isValidUrgency())
                    {
                        if (newRequest.hasDuplicateID(requests, requestCount))
                        {
                            cout << "\nRequest ID already exists. Please use a unique ID.";
                        }
                        else
                        {
                            if (newRequest.saveToFile())
                            {
                                requests[requestCount] = newRequest;
                                reliefRequests.push_back(newRequest);
                                if (newRequest.getUrgency() == "High")
                                {
                                    highPriorityRequests.push_back(newRequest);
                                }
                                requestCount++;

                                cout << "\nRelief Request added successfully!";

                                showRequestSummary(newRequest);
                            }
                            else
                            {
                                cout << "\nFailed to save request.";
                            }
                        }
                    }
                    else
                    {
                        cout << "\nInvalid request data. Request was not added.";
                    }
                }
                catch (const InvalidQuantity &e)
                {
                    cout << "\nError: " << e.what();
                }
            }
        }
        else if (choice == 2)
        {
            cout << "\n--- Requests Sorted by Urgency ---";

            vector<ReliefRequest> sortedRequests = reliefRequests;

            sort(sortedRequests.begin(), sortedRequests.end());

            for (int i = 0; i < sortedRequests.size(); i++)
            {
                sortedRequests[i].display();
            }

            cout << "\n--- High Priority Requests (List) ---";

            for (const ReliefRequest &request : highPriorityRequests)
            {
                request.display();
            }
        }
        else if (choice == 3)
        {
            string id;

            cout << "\nEnter Request ID to search: ";
            cin >> id;

            auto it = find_if(
                reliefRequests.begin(),
                reliefRequests.end(),
                [id](const ReliefRequest &request)
                {
                    return request.getRequestID() == id;
                });

            if (it != reliefRequests.end())
            {
                cout << "\nRequest Found!";
                it->display();
            }

            else
            {
                cout << "\nRequest not found.";
            }

            // Count high urgency requests
            int highUrgencyCount = count_if(
                reliefRequests.begin(),
                reliefRequests.end(),
                [](const ReliefRequest &request)
                {
                    return request.getUrgency() == "High";
                });

            cout << "\nTotal High Urgency Requests: "
                 << highUrgencyCount;
        }

        else if (choice == 4)
        {
            string id, newStatus;
            char confirm;

            cout << "\nEnter Request ID: ";
            cin >> id;

            cout << "Are you sure you want to update this request? (Y/N): ";
            cin >> confirm;

            if (confirm == 'Y' || confirm == 'y')
            {
                cout << "Enter New Status: ";
                cin.ignore();
                getline(cin, newStatus);

                if (requests[0].updateStatus(id, newStatus))
                {
                    for (int i = 0; i < requestCount; i++)
                    {
                        if (requests[i].getRequestID() == id)
                        {
                            requests[i].setStatus(newStatus);
                            reliefRequests[i].setStatus(newStatus);
                            break;
                        }
                    }
                }
            }
            else
            {
                cout << "\nUpdate cancelled.\n";
            }
        }

        else if (choice == 5)
        {
            string id;
            char confirm;

            cout << "\nEnter Request ID to delete: ";
            cin >> id;

            cout << "Are you sure you want to delete this request? (Y/N): ";
            cin >> confirm;

            if (confirm == 'Y' || confirm == 'y')
            {
                if (requests[0].deleteRequest(id))
                {
                    for (int i = 0; i < requestCount; i++)
                    {
                        if (requests[i].getRequestID() == id)
                        {
                            for (int j = i; j < requestCount - 1; j++)
                            {
                                requests[j] = requests[j + 1];
                            }
                            reliefRequests.erase(
                                reliefRequests.begin() + i);

                            highPriorityRequests.remove_if(
                                [id](const ReliefRequest &request)
                                {
                                    return request.getRequestID() == id;
                                });
                            requestCount--;
                            break;
                        }
                    }
                }
            }
            else
            {
                cout << "\nDelete cancelled.";
            }
        }

        else if (choice == 6)
        {
            cout << "\nExiting program.";
        }
        else
        {
            cout << "\nInvalid choice. Please try again.";
        }

    } while (choice != 6);

    return 0;
}
