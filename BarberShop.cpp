#include <iostream>
using namespace std;

// ---------------- Global variables (customer side) ----------------
int choice;
int service;
int appointmentBooked = 0;
int appointmentDay;
int appointmentTime;

char customerName[50];

// ---------------- Global variables (admin side) ----------------
int priceHaircut = 500;
int priceBeard = 300;
int priceCombo = 700;

int customersServed = 0;
int totalEarnings = 0;

const int ADMIN_PASSWORD = 1234;

// Function to get the price of a service
int getPrice(int s)
{
    switch (s)
    {
        case 1: return priceHaircut;
        case 2: return priceBeard;
        case 3: return priceCombo;
    }
    return 0;
}

// Function to display services (prices now come from variables)
void showServices()
{
    cout << "\n--- Available Barber Services ---\n";
    cout << "1. Haircut - Rs. " << priceHaircut << "\n";
    cout << "2. Beard Trim - Rs. " << priceBeard << "\n";
    cout << "3. Haircut + Beard - Rs. " << priceCombo << "\n";
}

// ====================== CUSTOMER PART ======================

// Function to book appointment
void bookAppointment()
{
    if (appointmentBooked == 1)
    {
        cout << "\nYou already have an appointment!\n";
        return;
    }

    cout << "\nEnter your name: ";
    cin >> customerName;

    showServices();

    cout << "\nSelect a service (1-3): ";
    cin >> service;

    if (service < 1 || service > 3)
    {
        cout << "Invalid service selection!\n";
        return;
    }

    cout << "\nEnter appointment day (1-30): ";
    cin >> appointmentDay;

    cout << "Enter appointment time (e.g. 2 for 2 PM): ";
    cin >> appointmentTime;

    appointmentBooked = 1;

    cout << "\nAppointment booked successfully!\n";
}

// Function to view appointment
void viewAppointment()
{
    if (appointmentBooked == 0)
    {
        cout << "\nNo appointment found!\n";
        return;
    }

    cout << "\n--- Your Appointment Details ---\n";
    cout << "Customer Name: " << customerName << endl;
    cout << "Service: ";

    switch (service)
    {
        case 1:
            cout << "Haircut";
            break;

        case 2:
            cout << "Beard Trim";
            break;

        case 3:
            cout << "Haircut + Beard";
            break;
    }

    cout << "\nDay: " << appointmentDay << endl;
    cout << "Time: " << appointmentTime << " PM" << endl;
}

// Function to cancel appointment
void cancelAppointment()
{
    if (appointmentBooked == 0)
    {
        cout << "\nNo appointment to cancel!\n";
    }
    else
    {
        appointmentBooked = 0;
        cout << "\nAppointment cancelled successfully!\n";
    }
}

// Customer menu
void customerMenu()
{
    do
    {
        cout << "\n===== BARBER SHOP CUSTOMER MENU =====\n";
        cout << "1. View Services\n";
        cout << "2. Book Appointment\n";
        cout << "3. View Appointment\n";
        cout << "4. Cancel Appointment\n";
        cout << "5. Customer Information\n";
        cout << "6. Back to Main Menu\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                showServices();
                break;

            case 2:
                bookAppointment();
                break;

            case 3:
                viewAppointment();
                break;

            case 4:
                cancelAppointment();
                break;

            case 5:
                if (appointmentBooked == 1)
                    cout << "\nCustomer: " << customerName << endl;
                else
                    cout << "\nNo customer information available!\n";
                break;

            case 6:
                cout << "\nGoing back to main menu...\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 6);
}

// ====================== ADMIN PART ======================

// Feature 0: Admin login (3 attempts)
bool adminLogin()
{
    int password;

    for (int attempt = 1; attempt <= 3; attempt++)
    {
        cout << "\nEnter admin password: ";
        cin >> password;

        if (password == ADMIN_PASSWORD)
        {
            cout << "\nLogin successful! Welcome, Admin.\n";
            return true;
        }

        cout << "Wrong password! Attempts left: " << 3 - attempt << endl;
    }

    return false;
}

// Feature 1: View current appointment (with price)
void adminViewAppointment()
{
    if (appointmentBooked == 0)
    {
        cout << "\nNo appointment is booked right now.\n";
        return;
    }

    cout << "\n--- Current Appointment (Admin View) ---\n";
    cout << "Customer Name: " << customerName << endl;
    cout << "Service Number: " << service << endl;
    cout << "Price: Rs. " << getPrice(service) << endl;
    cout << "Day: " << appointmentDay << endl;
    cout << "Time: " << appointmentTime << " PM" << endl;
}

// Feature 2: Mark appointment as completed (adds to earnings)
void completeAppointment()
{
    if (appointmentBooked == 0)
    {
        cout << "\nNo appointment to complete!\n";
        return;
    }

    int price = getPrice(service);

    totalEarnings = totalEarnings + price;
    customersServed++;
    appointmentBooked = 0;

    cout << "\nAppointment completed for " << customerName << ".\n";
    cout << "Rs. " << price << " added to earnings.\n";
}

// Feature 3: Cancel appointment (admin can cancel any appointment)
void adminCancelAppointment()
{
    if (appointmentBooked == 0)
    {
        cout << "\nNo appointment to cancel!\n";
        return;
    }

    appointmentBooked = 0;
    cout << "\nAppointment of " << customerName << " was cancelled by admin.\n";
}

// Feature 4: Update service prices
void updatePrices()
{
    int s, newPrice;

    showServices();

    cout << "\nWhich service price do you want to change (1-3): ";
    cin >> s;

    if (s < 1 || s > 3)
    {
        cout << "Invalid service selection!\n";
        return;
    }

    cout << "Enter new price: Rs. ";
    cin >> newPrice;

    if (newPrice <= 0)
    {
        cout << "Price must be greater than 0!\n";
        return;
    }

    switch (s)
    {
        case 1: priceHaircut = newPrice; break;
        case 2: priceBeard = newPrice; break;
        case 3: priceCombo = newPrice; break;
    }

    cout << "\nPrice updated successfully!\n";
}

// Feature 5: Earnings report
void showReport()
{
    cout << "\n--- Shop Report ---\n";
    cout << "Customers Served: " << customersServed << endl;
    cout << "Total Earnings: Rs. " << totalEarnings << endl;

    if (customersServed > 0)
        cout << "Average per Customer: Rs. " << totalEarnings / customersServed << endl;
}

// Admin menu
void adminMenu()
{
    int adminChoice;

    do
    {
        cout << "\n===== BARBER SHOP ADMIN MENU =====\n";
        cout << "1. View Current Appointment\n";
        cout << "2. Complete Appointment\n";
        cout << "3. Cancel Appointment\n";
        cout << "4. Update Service Prices\n";
        cout << "5. View Earnings Report\n";
        cout << "6. Logout\n";

        cout << "\nEnter your choice: ";
        cin >> adminChoice;

        switch (adminChoice)
        {
            case 1:
                adminViewAppointment();
                break;

            case 2:
                completeAppointment();
                break;

            case 3:
                adminCancelAppointment();
                break;

            case 4:
                updatePrices();
                break;

            case 5:
                showReport();
                break;

            case 6:
                cout << "\nLogged out successfully.\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (adminChoice != 6);
}

// ====================== MAIN ======================
int main()
{
    int mainChoice;

    do
    {
        cout << "\n===== WELCOME TO THE BARBER SHOP =====\n";
        cout << "1. Customer\n";
        cout << "2. Admin\n";
        cout << "3. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> mainChoice;

        switch (mainChoice)
        {
            case 1:
                customerMenu();
                break;

            case 2:
                if (adminLogin())
                    adminMenu();
                else
                    cout << "\nToo many wrong attempts! Access denied.\n";
                break;

            case 3:
                cout << "\nThank you for visiting our barber shop!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (mainChoice != 3);

    return 0;
}