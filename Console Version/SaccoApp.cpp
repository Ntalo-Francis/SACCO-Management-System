#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <limits>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <conio.h>
#include <regex>

using std::chrono::system_clock;//this uses the devices' time for weekly dues

const int MAX_MEMBERS = 800;
const int MAX_LOANS = 500;
const double LOAN_INTEREST_PERCENT = 30.0; // 30%
const int REGISTRATION_FEE = 10000; //every newly registered member pays 10000 ugx
const int WEEKLY_MINIMUM = 10000; // UGX required minimumly per week
const int WEEKLY_LATE_FEE = 3000; // charged for paying late
const int MEETING_ABSENT_FINE = 3000; //money for missing a meeting
const int MEETING_LATE_FINE = 1000; // UGX 1000 for late coming

// Profit tracking
long long totalRegFees = 0;
long long totalInterestAccrued = 0; // interest applied at loan approval
long long totalFines = 0;
//Domain classes -This uses encapsulation 
class Member {
private:
    std::string id;     // this for calling id"MM001" name and contact below
    std::string name;
    std::string contact;
    double savings;
    long long last_Saved_Week; // week number when last deposit was recorded
public:
    Member() : id(""), name(""), contact(""), savings(0.0), last_Saved_Week(0) {}
    Member(const std::string& id_, const std::string& name_, const std::string& contact_, double s, long long w)
        : id(id_), name(name_), contact(contact_), savings(s), last_Saved_Week(w) {}
        
    std::string getID() const {
         return id; 
        }
    void setID(const std::string& v) {
         id = v; 
        } 
         std::string getName() const {
        return name; }
    void setName(const std::string& v) {
         name = v;
         } std::string getContact() const { 
            return contact; 
        }
    void setContact(const std::string& v) {
         contact = v; 
        }
    double getSavings() const {
         return savings; 
        }
    void addSavings(double a, long long week) {
        if (a <= 0) throw std::invalid_argument("Contribution must be positive");
        savings += a;
        last_Saved_Week = week; 
    }
    void setSavings(double s) { 
        savings = s; 
    }
    long long getLastSavedWeek() const { 
        return last_Saved_Week; 
    }
    void setLastSavedWeek(long long w) { 
        last_Saved_Week = w; 
    }
    // apply fine  which is deducted from savings 
    double applyFine(long long fineAmount) {
        double deducted = 0.0;
        if (savings >= fineAmount) {
            savings -= fineAmount;
            deducted = (double)fineAmount;
        } else {
            deducted = savings;
            savings = 0.0;
        } return deducted; }
};
enum LoanStatus { PENDING = 0, APPROVED = 1, REJECTED = 2, CLEARED = 3 };

//encapuslation (private and public)
class Loan {
private:
    int loanID;
    std::string memberID;
    double amountRequested;
    double balance;
    LoanStatus status;
    std::string collateralDesc;
    double collateralValue;
    std::string witness1;
    std::string witness2;
public:
    Loan() : loanID(0), memberID(""), amountRequested(0), balance(0), status(PENDING),
             collateralDesc(""), collateralValue(0.0), witness1(""), witness2("") {}

    Loan(int id, const std::string& mid, double amt)
        : loanID(id), memberID(mid), amountRequested(amt), balance(amt), status(PENDING),
          collateralDesc(""), collateralValue(0.0), witness1(""), witness2("") {}

    int getLoanID() const {
         return loanID; 
        }
    void setLoanID(int v) {
         loanID = v; } 
         std::string getMemberID() const { 
            return memberID; 
        }
    void setMemberID(const std::string& v) {
         memberID = v; 
        }
    double getAmountRequested() const {
         return amountRequested; 
        }
    void setAmountRequested(double v) { 
        amountRequested = v; 
    }
    double getBalance() const { 
        return balance; 
    }
    void setBalance(double v) { 
        balance = v; 
    }
     LoanStatus getStatus() const {
         return status;
         }
    void setStatus(LoanStatus s) { 
        status = s;
     }
    void setCollateral(const std::string& d, double val) { 
        collateralDesc = d; collateralValue = val; 
    }
     std::string getCollateralDesc() const { 
        return collateralDesc; 
    }
    double getCollateralValue() const { 
        return collateralValue; 
    }
    void setWitnesses(const std::string& w1, const std::string& w2) { 
        witness1 = w1; witness2 = w2; 
    }
    std::string getWitness1() const { 
        return witness1;
     }
    std::string getWitness2() const { 
        return witness2; 
    }
};
//Global storage & counters
std::vector<Member> members;
std::vector<Loan> loans;
int last_Assigned_Number = 0;
int nextLoanID = 1;

//Utilities
void clearConsole() {
    system("cls || clear");
}
void pauseForEnter() {
    std::cout << "\nPress Enter to continue...";
    // consume leftover newline first
    if (std::cin.peek() == '\n') std::cin.get();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
void clearInput() {
    if (std::cin.fail()) std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
std::string makeMemberID(int n) {
    std::ostringstream oss;
    oss << "MM" << std::setw(3) << std::setfill('0') << n;
    return oss.str();
}
int parseMemberNumber(const std::string& id) {
    if (id.size() < 4) return 0;
    try { return std::stoi(id.substr(2)); } catch (...) { return 0; }
}
int find_By_ID(const std::string& id) {
    for (size_t i = 0; i < members.size(); ++i)
        if (members[i].getID() == id) return (int)i;
    return -1;
}
int find_by_name(const std::string& name) {
    for (size_t i = 0; i < members.size(); ++i)
        if (members[i].getName() == name) return (int)i;
    return -1;
}
long long weekNumber() {
    auto now = system_clock::now();
    auto days = std::chrono::duration_cast<std::chrono::hours>(now.time_since_epoch()).count() / 24;
    return days / 7; //weeks since first day of joining 
}

//Persistence
void loadData() {
    members.clear();
    loans.clear();
    last_Assigned_Number = 0;
    nextLoanID = 1;

    std::ifstream mf("members.txt");
    if (mf.is_open()) {
        std::string id, name, contact;
        double savings;
        long long lastWeek;

        while (getline(mf, id)) {
            if (!getline(mf, name)) break;
            if (!getline(mf, contact)) break;
            if (!(mf >> savings)) break;
            if (!(mf >> lastWeek)) break;
            mf.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            members.emplace_back(id, name, contact, savings, lastWeek);
            int num = parseMemberNumber(id);
            if (num > last_Assigned_Number) last_Assigned_Number = num;
            if ((int)members.size() >= MAX_MEMBERS)
             break;
        } mf.close();
    }
    std::ifstream lf("loans.txt");
    if (lf.is_open()) {
        while (!lf.eof()) {
            int lid; std::string mid; double amt; double bal; int statusInt;
            std::string collDesc; double collVal;
            std::string w1, w2;
            if (!(lf >> lid >> mid >> amt >> bal >> statusInt)) break;
            if (!(lf >> collDesc >> collVal >> w1 >> w2)) {
                collDesc = "-"; collVal = 0.0; w1 = "-"; w2 = "-";
            }
            Loan ln; ln.setLoanID(lid); ln.setMemberID(mid);
            ln.setAmountRequested(amt); ln.setBalance(bal); ln.setStatus((LoanStatus)statusInt);
            if (collDesc != "-") ln.setCollateral(collDesc, collVal);
            ln.setWitnesses((w1=="-"?"":w1),(w2=="-"?"":w2));

            // Loads loans that were approved or cleared only
            loans.push_back(ln);
            if (lid >= nextLoanID) nextLoanID = lid + 1;
            if ((int)loans.size() >= MAX_LOANS) break;
        } lf.close();
    }
    // this will load profits 
    std::ifstream pf("profits.txt");
    if (pf.is_open()) {
        pf >> totalRegFees >> totalInterestAccrued >> totalFines;
        pf.close();
    }
}
void saveData() {
    std::ofstream mf("members.txt");
    for (auto &m : members) {
        mf <<"Member ID: "<< m.getID() << "\n" <<"Name: "<< m.getName() << "\n" <<"Contact: "<< m.getContact() << "\n"
           <<"Saving: "<< m.getSavings() << "\n"<< "\n";
    } mf.close();

    std::ofstream lf("loans.txt");
    for (auto &ln : loans) {
        lf << ln.getLoanID() << " " << ln.getMemberID() << " "
           << ln.getAmountRequested() << " " << ln.getBalance() << " "
           << (int)ln.getStatus() << " "
           << (ln.getCollateralDesc().empty() ? "-" : ln.getCollateralDesc()) << " "
           << ln.getCollateralValue() << " "
           << (ln.getWitness1().empty() ? "-" : ln.getWitness1()) << " "
           << (ln.getWitness2().empty() ? "-" : ln.getWitness2()) << "\n";
        }

    lf.close();
    std::ofstream pf("profits.txt");
    pf << totalRegFees << " " << totalInterestAccrued << " " << totalFines << "\n";
    pf.close();
}
//assigning IDs
std::string nextMemberID() {
    if (last_Assigned_Number >= MAX_MEMBERS) throw std::runtime_error("Maximum member count reached");
    ++last_Assigned_Number;
    return makeMemberID(last_Assigned_Number);
}
void register_Member() {
    clearConsole();
    std::cout << "   Register New Member \n";

    try {
        if ((int)members.size() >= MAX_MEMBERS) {
            std::cout << "Member limit reached.\n";
            pauseForEnter();
            return;
        }
        clearInput(); // clears any leftover input
         std::string name;
        std::string contact;
        bool valid = false;
        int attempts = 0;

        //Name validation: letters + spaces, at least 2 words
        attempts = 0;
        valid = false;
        do {
            std::cout << "Enter member full name: ";
            std::getline(std::cin, name);

            // Trim leading or trailing spaces
            size_t first = name.find_first_not_of(' ');
            if (first == std::string::npos) {
                name.clear(); // all spaces -> treated as empty
            } else {
                size_t last = name.find_last_not_of(' ');
                name = name.substr(first, (last - first + 1)); 
            }
            // Check only letters and spaces
            bool lettersOnly = !name.empty() &&
                std::all_of(name.begin(), name.end(), [](unsigned char c) {
                    return std::isalpha(c) || std::isspace(c);}
                );
            // Check if at least 2 names are input
            int wordCount = 0;
            std::istringstream iss(name);
            std::string word;
            while (iss >> word) wordCount++;

            valid = lettersOnly && (wordCount >= 2);

            if (!valid) {
                attempts++;
                std::cout << "Invalid name! Enter atleast 2 full names and only letters/spaces.\n";
                if (attempts >= 3) {
                    std::cout << "Too many failed attempts. Registration cancelled.\n";
                    pauseForEnter();
                    return; 
                }
            }
        } while (!valid);

        //Contact validation: exactly 10 digits
        attempts = 0;
        valid = false;
        do {
            std::cout << "Enter contact: ";
            std::getline(std::cin, contact);
            size_t first = contact.find_first_not_of(' ');
            if (first == std::string::npos) contact.clear();
            else {
                size_t last = contact.find_last_not_of(' ');
                contact = contact.substr(first, (last - first + 1));
            }
            valid = (contact.size() == 10 && std::all_of(contact.begin(), contact.end(), ::isdigit));

            if (!valid) {
                attempts++;
                std::cout << "Invalid contact! Must be exactly 10 digits.\n";
                if (attempts >= 3) {
                    std::cout << "Too many failed attempts. Registration cancelled.\n";
                    pauseForEnter();
                    return;
                }
            }
        } while (!valid);
        //if all validation is passed, register member
        std::string id = nextMemberID(); // generate ID
        long long w = weekNumber();
        Member m(id, name, contact, 0.0, w);

        totalRegFees += REGISTRATION_FEE;for (const auto& member : members) {
    if (member.getName() == name && member.getContact() == contact) {
        std::cout << "Member already registered.\n";
        pauseForEnter();
        return;
    }
}
        members.push_back(m);
        std::cout << "Registered successfully.\n Assigned ID: " << id << "\n";
        std::cout << "Registration fee of " << REGISTRATION_FEE<< " UGX recorded.\n";
    } catch (std::exception &ex) {
        std::cout << "Error: " << ex.what() << "\n";
    } pauseForEnter();
}
void viewAllMembers() {
    clearConsole();
    std::cout << "   All Members    \n";
    if (members.empty()) std::cout << "No members registered.\n";
    else {
        for (auto &m : members) {
            std::cout << m.getID() << " | " << m.getName() << " | Contact: " << m.getContact()
                 << " | Savings: " << std::fixed << std::setprecision(0) << m.getSavings() << " UGX\n"; }
    } pauseForEnter();
}
void searchByName() {
    clearConsole();
    std::cout << "   Search Member\n";
    clearInput();
    std::string name; std::cout << "Enter name to search: "; getline(std::cin, name);
    int idx = find_by_name(name);
    if (idx == -1) std::cout << "Member not found.\n";
    else {
        Member &m = members[idx];
        std::cout << "Found: " << m.getID() << " | " << m.getName() 
                  << " | Savings: " << std::fixed << std::setprecision(0) << m.getSavings() << " UGX\n";
    } pauseForEnter();
}
void removeMember() {
    clearConsole();
    std::cout << "   Remove Member \n";
    std::string id; std::cout << "Enter Member ID: "; std::cin >> id;
    int idx = find_By_ID(id);
    if (idx == -1) {
        std::cout << "Member not found.\n"; pauseForEnter(); return;}
    // remove loans of this member
    loans.erase(std::remove_if(loans.begin(), loans.end(), [&](const Loan& ln){ return ln.getMemberID() == id; }), loans.end());
    members.erase(members.begin() + idx);
    std::cout << "Member " << id << " removed and their loans (if any) deleted.\n";
    pauseForEnter();
}
void deposit() {
    clearConsole();
    std::cout << "   Add savings \nEnter Member ID:";
    std::string id; std::cin >> id;
    int idx = find_By_ID(id);
    if (idx == -1) {
        std::cout << "Member not found.\n"; pauseForEnter();
        return;
    }
    std::string input;
double amt = 0.0;
    std::cout << "Enter amount (UGX): ";
    while (!(std::cin >> amt) || amt <= 0) {
        std::cout << "Invalid amount. Enter positive number: "; clearInput();
    }  
    long long w = weekNumber();
    try { members[idx].addSavings(amt, w);
          std::cout << "Contribution recorded. New savings: " 
                  << std::fixed << std::setprecision(0) << members[idx].getSavings() << " UGX\n";
    } catch (std::exception &ex) {
        std::cout << "Error: " << ex.what() << "\n";
    } pauseForEnter();
}

void WeeklyDues() {
    clearConsole();
    std::cout << "   Process Weekly Dues \n";
    long long curWeek = weekNumber();
    int chargedCount = 0;
    for (auto& m : members) {
    if (m.getLastSavedWeek() < curWeek) {
        // Member has not deposited this week, charge late fee
        double deducted = WEEKLY_LATE_FEE;
        m.applyFine(deducted);
        totalFines += deducted;
        chargedCount++;
        std::cout << m.getName() << " did not deposit this week. "<< "Late fee of " << std::fixed << 
        std::setprecision(0)<< deducted << " UGX applied.\n";
    }
}
    std::cout << "\nProcessed weekly dues. Late fee applied to "<< chargedCount << " member(s).\n";
    pauseForEnter();
}
void meetingFines() {//deductions for fines for those missed meetings
    clearConsole();
    std::cout << "   Meeting fines  \n";
    clearInput();
    std::string id; std::cout << "Enter Member ID: "; getline(std::cin, id);
    int idx = find_By_ID(id);
    if (idx == -1)
     { std::cout << "Member not found.\n"; pauseForEnter(); 
        return; 
    }
    std::cout << "Options:\n1. Absent (fine " << MEETING_ABSENT_FINE << " UGX)\n2. Late (fine " << MEETING_LATE_FINE << " UGX)\nChoice: ";
    int ch; if (!(std::cin >> ch)) { std::cout << "Invalid choice.\n"; 
        clearInput(); 
        pauseForEnter();
         return;
         }
    if (ch == 1) {
        members[idx].applyFine(MEETING_ABSENT_FINE);
        totalFines += MEETING_ABSENT_FINE;
        std::cout << "Absent fine applied to " << id << "\n";
    } else if (ch == 2) {
        members[idx].applyFine(MEETING_LATE_FINE);
        totalFines += MEETING_LATE_FINE;
        std::cout << "Late fine applied to " << id << "\n";
    } else std::cout << "Invalid option.\n";
    pauseForEnter();
}
void showProfits() {//this displays profits made
    clearConsole();
    std::cout << "=============================\n";
    std::cout << "     PROFITS SUMMARY (UGX)   \n";
    std::cout << "=============================\n\n";
    std::cout << std::left << std::setw(35) << "Registration Fees Collected:" << std::right << totalRegFees << "\n";
    std::cout << std::left << std::setw(35) << "Loan Interests Accrued:" << std::right << totalInterestAccrued << "\n";
    std::cout << std::left << std::setw(35) << "Fines (Late + Meeting):" << std::right << totalFines << "\n";
    std::cout << std::string(45, '-') << "\n";
    long long grand = totalRegFees + totalInterestAccrued + totalFines;
    std::cout << std::left << std::setw(35) << "TOTAL PROFITS:" << std::right << grand << "\n";
    std::cout << std::string(45, '=') << "\n";
    pauseForEnter();
}
//for loan processing
void applyLoan() { 
    clearConsole();
    std::cout << "   Apply for Loan \n";
    std::string mid; std::cout << "Enter Member ID: "; std::cin >> mid;
    int mIdx = find_By_ID(mid);
    if (mIdx == -1) { std::cout << "Member not found.\n"; pauseForEnter(); return;
     }
    // check existing active loan
    for (auto &ln : loans) {
        if (ln.getMemberID() == mid && (ln.getStatus() == PENDING || ln.getStatus() == APPROVED)) {
            std::cout << "Member has an active loan; cannot apply again.\n"; pauseForEnter(); return;
        }
    }
    double amount; std::cout << "Enter requested loan amount (UGX): ";
    while (!(std::cin >> amount) || amount <= 0) {
        std::cout << "Invalid amount. Enter positive: "; clearInput();
    }
    double memberSavings = members[mIdx].getSavings();
    bool savingsOk = (memberSavings >= 0.3 * amount);

    clearInput();
    std::string collateralDesc; std::cout << "Enter collateral description: "; getline(std::cin, collateralDesc);
    if (collateralDesc.empty()) collateralDesc = "-";
    double collateralVal; std::cout << "Enter estimated collateral value (UGX): ";
    while (!(std::cin >> collateralVal) || collateralVal < 0) {
        std::cout << "Invalid value. Enter non-negative number: "; clearInput();
    }
    clearInput();
    std::string w1, w2;
    std::cout << "Enter Witness 1 Member ID: "; getline(std::cin, w1);
    std::cout << "Enter Witness 2 Member ID: "; getline(std::cin, w2);
    //here Validate witnesses ie must exist and cannot be applicant
    bool w1_exists = (w1.empty() ? false : (find_By_ID(w1) != -1));
    bool w2_exists = (w2.empty() ? false : (find_By_ID(w2) != -1));
    bool witnessesOk = w1_exists && w2_exists;

    if (w1 == mid || w2 == mid) {
        std::cout << "Rejected: Applicant cannot be listed as a witness.\n";
        // this rejects applicant from listing oneself as a witness
        pauseForEnter();
        return;
    }
    if (!witnessesOk) {
        std::cout << "Rejected: Witnesses not valid or not found in members list.\n";
        pauseForEnter();
        return;
    }
    if (!savingsOk) {// All preliminary witness checks passed. Now check savings and collateral.
        std::cout << "Rejected: Member savings less than 30% of requested amount.\n";
        double maxLoan = (memberSavings <= 0.0) ? 0.0 : (memberSavings / 0.3);
        std::cout << "Based on savings (" << std::fixed << std::setprecision(0) << memberSavings << " UGX), you can request up to: " << std::floor(maxLoan) << " UGX\n";
        pauseForEnter();
        return;
    }
    if (collateralVal < amount) {
        std::cout << "Rejected: collateral estimated value (" << std::fixed << std::setprecision(0) << collateralVal << " UGX) is less than requested loan (" << std::fixed << std::setprecision(0) << amount << " UGX).\n";
        double maxLoan = (memberSavings <= 0.0) ? 0.0 : (memberSavings / 0.3);
        std::cout << "Suggestion: Based on your savings you could request up to: " << std::floor(maxLoan) << " UGX\n";
        pauseForEnter();
        return;
    }
    // Passed all checks => APPROVE and record loan
    Loan ln(nextLoanID++, mid, amount);
    ln.setCollateral(collateralDesc, collateralVal);
    ln.setWitnesses(w1, w2);
    ln.setStatus(APPROVED);
    double interest = amount * (LOAN_INTEREST_PERCENT / 100.0);
    ln.setBalance(amount + interest);
    totalInterestAccrued += (long long)std::round(interest);
    loans.push_back(ln);
    std::cout << "Loan Approved.\n Interest " << LOAN_INTEREST_PERCENT << "% applied (" << std::fixed << std::setprecision(0) << interest << " UGX).\n";
    std::cout << "Total balance to repay: " << std::fixed << std::setprecision(0) << ln.getBalance() << " UGX\n";
    pauseForEnter();
}
void repayLoan() {
    clearConsole();
    std::cout << "   Repay Loan \n";
    std::cout << "Enter Loan ID: ";
    int id; if (!(std::cin >> id)) { 
        std::cout << "Invalid ID.\n"; 
        clearInput(); 
        pauseForEnter(); 
        return;
     }
    for (auto &ln : loans) {
        if (ln.getLoanID() == id && ln.getStatus() == APPROVED) {
            double amt; std::cout << "Enter repayment amount: ";
            while (!(std::cin >> amt) || amt <= 0) {
                std::cout << "Invalid amount. Enter positive: "; clearInput();
            }
            double newBal = ln.getBalance() - amt;
            if (newBal <= 0.0) {
                ln.setBalance(0.0);
                ln.setStatus(CLEARED);
                std::cout << "Loan fully repaid and cleared.\n";
            } else {
                ln.setBalance(newBal);
                std::cout << "Partial repayment recorded.\n Remaining balance: " << std::fixed << std::setprecision(0) << ln.getBalance() << " UGX\n";
            } pauseForEnter();
              return;
            }
    }   std::cout << "Loan not found or not in approved state.\n";
        pauseForEnter();
}
//lists all registered members and their savings
void summary_report() {
    clearConsole();
    std::cout << "   All Members Summary Report\n";
    if (members.empty()) std::cout << "No members.\n";
    else {
        for (auto &m : members) {
            std::cout << m.getID() << " | " << m.getName()
                 << " | Contact: " << m.getContact()
                 << " | Savings: " << std::fixed << std::setprecision(0) << m.getSavings() << " UGX\n";}
    } pauseForEnter();
}
void Detailed_report() {
    clearConsole();
    std::cout << "   Member Detailed Report\nEnter Member ID:";
    std::string id; std::cin >> id;
    int idx = find_By_ID(id);
    if (idx == -1) {
         std::cout << "Member not found.\n"; 
         pauseForEnter(); 
         return;
         }
    Member &m = members[idx];
    std::cout << "Member: " << m.getID() << " | " << m.getName() << " | Contact: " << m.getContact() << "\n";
    std::cout << "Savings: " << std::fixed << std::setprecision(0) << m.getSavings() << " UGX\n";
    std::cout << "\nLoans for member :\n";
    bool any = false;
    for (auto &ln : loans) {
        if (ln.getMemberID() == id) {
            any = true;
            std::string st;
            if (ln.getStatus() == PENDING) st = "PENDING";
            else if (ln.getStatus() == APPROVED) st = "APPROVED";
            else if (ln.getStatus() == REJECTED) st = "REJECTED";
            else st = "CLEARED";
            std::cout << "LoanID: " << ln.getLoanID()
                 << " | Requested: " << std::fixed << std::setprecision(0) << ln.getAmountRequested()
                 << " | Balance: " << std::fixed << std::setprecision(0) << ln.getBalance()
                 << " | Status: " << st
                 << " | Collateral: " << (ln.getCollateralDesc().empty() ? "-" : ln.getCollateralDesc())
                 << " (" << std::fixed << std::setprecision(0) << ln.getCollateralValue() << " UGX)"
                 << " | Witnesses: " << (ln.getWitness1().empty() ? "-" : ln.getWitness1())
                 << ", " << (ln.getWitness2().empty() ? "-" : ln.getWitness2()) << "\n";
                }
    }   if (!any) std::cout << "No recorded loans for this member.\n";
        pauseForEnter();
}
void reportLoansStatus() {
    clearConsole();
    std::cout << "   Loans Status Report\nEnter status to filter (PENDING, APPROVED, REJECTED, CLEARED) or ALL:";
    std::string s; std::cin >> s;
    std::transform(s.begin(), s.end(), s.begin(), ::toupper);
    bool any=false;
    for (auto &ln : loans) {
        std::string st;
        if (ln.getStatus() == PENDING) st = "PENDING";
        else if (ln.getStatus() == APPROVED) st = "APPROVED";
        else if (ln.getStatus() == REJECTED) st = "REJECTED";
        else st = "CLEARED";
        if (s == "ALL" || s == st) {
            any = true;
            std::cout << "LoanID: " << ln.getLoanID()
                 << " | Member: " << ln.getMemberID()
                 << " | Requested: " << std::fixed << std::setprecision(0) << ln.getAmountRequested()
                 << " | Balance: " << std::fixed << std::setprecision(0) << ln.getBalance()
                 << " | Status: " << st
                 << " | Collateral: " << (ln.getCollateralDesc().empty() ? "-" : ln.getCollateralDesc())
                 << " (" << std::fixed << std::setprecision(0) << ln.getCollateralValue() << " UGX)"
                 << " | Witnesses: " << (ln.getWitness1().empty() ? "-" : ln.getWitness1())
                 << ", " << (ln.getWitness2().empty() ? "-" : ln.getWitness2()) << "\n";}
    }   if (!any) std::cout << "No loans matching criteria.\n";
        pauseForEnter();
}
//Project Menus
void memberMenu() {//this displays the  menu for editting members
    while (true) {
        clearConsole();
        std::cout << "   MEMBER OPTIONS \n";
        std::cout << "1. Register member\n2. View all members\n3. Search member by name\n4. Remove / Quit member\n0. Main menu\nChoice: ";
        int ch; if (!(std::cin >> ch)) { std::cout << "Invalid input.\n"; clearInput(); continue; }
        if (ch == 1) register_Member();
        else if (ch == 2) viewAllMembers();
        else if (ch == 3) searchByName();
        else if (ch == 4) removeMember();
        else if (ch == 0) { saveData(); return; }
        else { std::cout << "Invalid choice.\n"; pauseForEnter(); }
    }
}
void savingsMenu() {
    while (true) {
        clearConsole();
        std::cout << "   SAVINGS OPTIONS\n1. Record contributions\n2. Check total savings\n3. Process weekly dues (charge late fees)\n";
        std::cout << "4. Meeting (absent/late fines)\n5. View Profits (fees / interests / fines)\n0. Main menu\nChoice: ";

        int ch;
        if (!(std::cin >> ch)) {
            std::cout << "Invalid input.\n";
            clearInput();
            continue;
        }
        if (ch == 1) deposit();
        else if (ch == 2) {
            clearConsole();
            double total = 0.0;
            for (auto &m : members) total += m.getSavings();
            std::cout << "=============================\n";
            std::cout << "    TOTAL SAVINGS REPORT     \n";
            std::cout << "=============================\n\n";
            std::cout << "Total savings across all members: " << std::fixed << std::setprecision(0) << total << " UGX\n";
            pauseForEnter(); }
        else if (ch == 3) WeeklyDues();
        else if (ch == 4) meetingFines();
        else if (ch == 5) showProfits();
        else if (ch == 0) {
            saveData();
            return; }
        else {
            std::cout << "Invalid choice.\n";
            pauseForEnter();
        }
    }
}
void loanMenu() {
    while (true) {
        clearConsole();
        std::cout << "   LOAN OPTIONS\n1. Apply loan\n2. Repay loan\n0. Main menu\nChoice:";
        int ch; if (!(std::cin >> ch)) { std::cout << "Invalid input.\n"; 
            clearInput(); 
            continue; 
        }
        if (ch == 1) applyLoan();
        else if (ch == 2) repayLoan();
        else if (ch == 0) { saveData(); return; }
        else { 
            std::cout << "Invalid choice.\n"; 
            pauseForEnter(); }
        }
}
void reportsMenu() {
    while (true) {
        clearConsole();
        std::cout << "   REPORT OPTIONS \n1. All Members Summary Report\n2. Member Detailed Report\n3. Loans Status Report\n0. Main menu\nChoice:";
        int ch; if (!(std::cin >> ch)) { std::cout << "Invalid input.\n"; 
            clearInput(); 
            continue; 
        }
        if (ch == 1) summary_report();
        else if (ch == 2) Detailed_report();
        else if (ch == 3) reportLoansStatus();
        else if (ch == 0) {
             saveData(); 
             return;
             }
        else {
             std::cout << "Invalid choice.\n"; 
             pauseForEnter(); 
            }
    }
}
void mainMenu() {
    while (true) {
        clearConsole();
        std::cout << "========================================================\n";
        std::cout << "      FRIENDS@HEART SACCO MANAGEMENT SYSTEM MENU\n";
        std::cout << "========================================================\n";
        std::cout << "1. Members\n2. Savings\n3. Loans\n4. Reports\n5. Logout\nChoice: ";
        int ch; if (!(std::cin >> ch)) { std::cout << "Invalid input.\n"; clearInput(); continue; }
        if (ch == 1) memberMenu();
        else if (ch == 2) savingsMenu();
        else if (ch == 3) loanMenu();
        else if (ch == 4) reportsMenu();
        else if (ch == 5) {
             saveData(); std::cout << "Exiting...\n"; break; 
            }
        else { 
            std::cout << "Invalid choice.\n"; 
            pauseForEnter(); 
        }
     }
}
//Authentication helper to assist in hiding the password input during log in
std::string getHiddenPassword() {
    std::string password;
    char ch;
    while ((ch = _getch()) != '\r') { // Enter key
        if (ch == '\b') {
            if (!password.empty()) {
                password.pop_back();
                std::cout << "\b \b";}
        } else {
            password += ch;
            std::cout << '*';  //shows asterisk for each character input  
        }
    } 
     std::cout << std::endl;
        return password;
}
//Authentication, editable & changeable passwords
struct User {
    std::string username;
    std::string password;
};
std::vector<User> users;
// Load users from file
void loadUsers() {
    users.clear();
    std::ifstream file("users.txt");
    if (file.is_open()) {
        std::string u, p;
        while (file >> u >> p) {
            users.push_back({u, p});
        }
        file.close();
    } else {
     // Default users if file doesn't exist
        users.push_back({"admin", "1234"});
        users.push_back({"clerk", "5678"});
    }
}
// Save users to file
void saveUsers() {
    std::ofstream file("users.txt");
    for (auto &u : users) {
        file << u.username << " " << u.password << "\n";
    }
    file.close();
}

bool changePassword() {
    clearConsole();
    std::string uname, oldPass, newPass;
    std::cout << "=== Change Password ===\nUsername: ";
    std::cin >> uname;
    std::cout << "Current Password: ";
    oldPass = getHiddenPassword();

    for (auto &u : users) {
        if (u.username == uname && u.password == oldPass) {
            std::cout << "Enter New Password: ";
            newPass = getHiddenPassword();
            u.password = newPass;
            saveUsers();
            std::cout << "Password changed successfully!\n";
            pauseForEnter();
            return true;
        }
    }
    std::cout << "Incorrect username or password.\n";
    pauseForEnter();
    return false;
}
bool forgotPassword() {
    clearConsole();
    std::cout << " Forgot Password \n";
    std::cout << "Error: Password reset not allowed. Please contact system admin.\n";
    pauseForEnter();
    return false;
}
bool authenticate(std::string &currentUser) {
    loadUsers();
    int attempts = 0;
    while (attempts < 3) {
        clearConsole();
        std::cout << "=========================================================\n";
        std::cout << "   WELCOME TO FRIENDS@HEART SACCO MANAGEMENT SYSTEM\n";
        std::cout << "=========================================================\n";
        std::cout << "\n1. Login\n2. Change Password\n3. Forgot Password\nChoice: ";
        int choice;
        std::cin >> choice;
        clearInput();

        if (choice == 2) { changePassword(); continue; }
        if (choice == 3) { forgotPassword(); continue; }

        std::string user, pass;
        std::cout << "Username: ";
        std::cin >> user;
        std::cout << "Password: ";
        pass = getHiddenPassword();

        for (auto &u : users) {
            if (u.username == user && u.password == pass) {
                currentUser = user;
                return true;
            }
        }
        std::cout << "Invalid credentials.\n";
        attempts++;
        pauseForEnter();
    }
    return false;
}
int main() {
    loadData();
    std::string user;
    if (!authenticate(user)) {
        std::cout << "Too many failed attempts. Exiting.\n";
        return 0;}
    std::cout << "Log in successfull\n";
    pauseForEnter();
    mainMenu();
    saveData();
    return 0;
}