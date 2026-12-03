
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <memory>
#include <cmath>
#include <sstream>

using namespace std;

// Module 6: Enum for menu choices.
enum class MenuChoice {
    ADD_SUBSCRIPTION = 1,
    VIEW_SUBSCRIPTIONS = 2,
    VIEW_TOTALS = 3,
    REMOVE_SUBSCRIPTION = 4,
    EXIT_PROGRAM = 5
};

// Base class for all subscriptions.
class Subscription {
private:
    string name;
    string dueDate;

public:
    Subscription(string subscriptionName, string billingDate) {
        name = subscriptionName;
        dueDate = billingDate;
    }

    virtual ~Subscription() = default;

    string GetName() const {
        return name;
    }

    string GetDueDate() const {
        return dueDate;
    }

    // Module 5: Virtual functions for polymorphism.
    virtual double GetMonthlyCost() const = 0;
    virtual double GetBillingCost() const = 0;
    virtual string GetBillingType() const = 0;
};

// Module 4: MonthlySubscription inherits from Subscription.
class MonthlySubscription : public Subscription {
private:
    double monthlyCost;

public:
    MonthlySubscription(string name, double cost, string date)
        : Subscription(name, date) {
        monthlyCost = cost;
    }

    // Module 5: Override virtual functions.
    double GetMonthlyCost() const override {
        return monthlyCost;
    }

    double GetBillingCost() const override {
        return monthlyCost;
    }

    string GetBillingType() const override {
        return "Monthly";
    }
};

// Module 4: AnnualSubscription inherits from Subscription.
class AnnualSubscription : public Subscription {
private:
    double annualCost;

public:
    AnnualSubscription(string name, double cost, string date)
        : Subscription(name, date) {
        annualCost = cost;
    }

    // Module 5: Override virtual functions.
    double GetMonthlyCost() const override {
        return annualCost / 12.0;
    }

    double GetBillingCost() const override {
        return annualCost;
    }

    string GetBillingType() const override {
        return "Annual";
    }
};

// Manages the user's subscription collection.
class SubscriptionTracker {
private:
    // Stores both monthly and annual subscriptions.
    vector<unique_ptr<Subscription>> subscriptions;

    // Reads a valid whole number.
    bool GetIntegerInput(int& value) {
        string line;

        while (getline(cin, line)) {
            stringstream input(line);
            char extra;

            if (input >> value && !(input >> extra)) {
                return true;
            }

            cout << "Invalid input. Enter a whole number: ";
        }

        return false;
    }

    // Reads a valid nonnegative cost.
    bool GetCostInput(double& cost) {
        string line;

        while (getline(cin, line)) {
            stringstream input(line);
            char extra;

            if (input >> cost &&
                isfinite(cost) &&
                cost >= 0 &&
                !(input >> extra)) {
                return true;
            }

            cout << "Enter a valid nonnegative cost: ";
        }

        return false;
    }

    // Displays the program menu.
    void DisplayMenu() const {
        cout << "\n===== MONTHLY SUBSCRIPTION TRACKER =====\n";
        cout << "1. Add a subscription\n";
        cout << "2. View all subscriptions\n";
        cout << "3. View monthly and yearly totals\n";
        cout << "4. Remove a subscription\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
    }

public:
    // Adds a monthly or annual subscription.
    bool AddSubscription() {
        string name;
        string dueDate;
        double cost;

        cout << "\nEnter subscription name: ";

        if (!getline(cin, name)) {
            return false;
        }

        while (name.find_first_not_of(" \t") == string::npos) {
            cout << "Name cannot be empty. Enter a name: ";

            if (!getline(cin, name)) {
                return false;
            }
        }

        cout << "\nChoose subscription type:\n";
        cout << "1. Monthly subscription\n";
        cout << "2. Annual subscription\n";
        cout << "Enter your choice: ";

        int type;

        if (!GetIntegerInput(type)) {
            return false;
        }

        while (type != 1 && type != 2) {
            cout << "Invalid choice. Enter 1 for monthly or 2 for annual: ";

            if (!GetIntegerInput(type)) {
                return false;
            }
        }

        if (type == 1) {
            cout << "Enter monthly cost ($): ";
        } else {
            cout << "Enter annual cost ($): ";
        }

        if (!GetCostInput(cost)) {
            return false;
        }

        cout << "Enter billing date: ";

        if (!getline(cin, dueDate)) {
            return false;
        }

        if (dueDate.find_first_not_of(" \t") == string::npos) {
            dueDate = "Not specified";
        }

        // Create the correct subscription type.
        if (type == 1) {
            subscriptions.push_back(
                make_unique<MonthlySubscription>(name, cost, dueDate)
            );
        } else {
            subscriptions.push_back(
                make_unique<AnnualSubscription>(name, cost, dueDate)
            );
        }

        cout << "\nSubscription added successfully!\n";

        return true;
    }

    // Displays all subscriptions.
    void ViewSubscriptions() const {
        if (subscriptions.empty()) {
            cout << "\nNo subscriptions have been added yet.\n";
            return;
        }

        cout << fixed << setprecision(2);
        cout << "\n========== YOUR SUBSCRIPTIONS ==========\n";

        for (size_t i = 0; i < subscriptions.size(); i++) {
            cout << "\nSubscription #" << i + 1 << '\n';
            cout << "Name: "
                 << subscriptions[i]->GetName() << '\n';

            cout << "Billing type: "
                 << subscriptions[i]->GetBillingType() << '\n';

            cout << "Billing cost: $"
                 << subscriptions[i]->GetBillingCost();

            if (subscriptions[i]->GetBillingType() == "Monthly") {
                cout << " per month\n";
            } else {
                cout << " per year\n";
            }

            cout << "Monthly equivalent: $"
                 << subscriptions[i]->GetMonthlyCost() << '\n';

            cout << "Billing date: "
                 << subscriptions[i]->GetDueDate() << '\n';
        }
    }

    // Calculates total monthly expenses.
    double CalculateMonthlyTotal() const {
        double total = 0.0;

        for (const auto& subscription : subscriptions) {
            total += subscription->GetMonthlyCost();
        }

        return total;
    }

    // Displays monthly and yearly totals.
    void DisplayYearlyTotal() const {
        double monthlyTotal = CalculateMonthlyTotal();
        double yearlyTotal = monthlyTotal * 12;

        cout << fixed << setprecision(2);

        cout << "\n========== SUBSCRIPTION TOTALS ==========\n";
        cout << "Total monthly cost: $" << monthlyTotal << '\n';
        cout << "Estimated yearly cost: $" << yearlyTotal << '\n';
    }

    // Removes a subscription.
    void RemoveSubscription() {
        if (subscriptions.empty()) {
            cout << "\nThere are no subscriptions to remove.\n";
            return;
        }

        ViewSubscriptions();

        cout << "\nEnter the subscription number to remove: ";

        int number;

        if (!GetIntegerInput(number)) {
            return;
        }

        while (number < 1 ||
               number > static_cast<int>(subscriptions.size())) {
            cout << "Invalid selection. Enter a number from 1 to "
                 << subscriptions.size() << ": ";

            if (!GetIntegerInput(number)) {
                return;
            }
        }

        subscriptions.erase(subscriptions.begin() + number - 1);

        cout << "Subscription removed successfully!\n";
    }

    // Runs the program.
    void Run() {
        int choice = 0;

        bool running = true;

        while (running) {
            DisplayMenu();

            if (!GetIntegerInput(choice)) {
                cout << "\nInput ended. Closing program.\n";
                break;
            }

            // Module 6: Using the enum in the switch statement.
            switch (static_cast<MenuChoice>(choice)) {

                case MenuChoice::ADD_SUBSCRIPTION:
                    if (!AddSubscription()) {
                        running = false;
                    }
                    break;

                case MenuChoice::VIEW_SUBSCRIPTIONS:
                    ViewSubscriptions();
                    break;

                case MenuChoice::VIEW_TOTALS:
                    DisplayYearlyTotal();
                    break;

                case MenuChoice::REMOVE_SUBSCRIPTION:
                    RemoveSubscription();
                    break;

                case MenuChoice::EXIT_PROGRAM:
                    cout << "Thank you for using the tracker!\n";
                    running = false;
                    break;

                default:
                    cout << "Invalid choice. Select 1 through 5.\n";
            }
        }
    }
};

// Starts the application.
int main() {
    SubscriptionTracker tracker;

    tracker.Run();

    return 0;
}
