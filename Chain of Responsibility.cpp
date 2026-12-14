#include <iostream>
#include <string>
#include <memory>

// Request Object: Holds the details of the action to be processed
struct ExpenseRequest {
    std::string description;
    double amount;
};

// Handler Interface
class Approver {
protected:
    std::shared_ptr<Approver> nextApprover;

public:
    virtual ~Approver() = default;

    void setNext(std::shared_ptr<Approver> next) {
        nextApprover = std::move(next);
    }

    virtual void processRequest(const ExpenseRequest& request) const {
        if (nextApprover) {
            nextApprover->processRequest(request);
        } else {
            std::cout << "[Rejected] '" << request.description 
                      << "' ($" << request.amount << ") exceeds all approval limits.\n";
        }
    }
};

// Concrete Handlers
class TeamLead : public Approver {
public:
    void processRequest(const ExpenseRequest& request) const override {
        if (request.amount <= 500.0) {
            std::cout << "[Team Lead] Approved '" << request.description 
                      << "' ($" << request.amount << ").\n";
        } else {
            Approver::processRequest(request); // Forward up the chain
        }
    }
};

class DepartmentManager : public Approver {
public:
    void processRequest(const ExpenseRequest& request) const override {
        if (request.amount <= 2500.0) {
            std::cout << "[Department Manager] Approved '" << request.description 
                      << "' ($" << request.amount << ").\n";
        } else {
            Approver::processRequest(request); // Forward up the chain
        }
    }
};

class Director : public Approver {
public:
    void processRequest(const ExpenseRequest& request) const override {
        if (request.amount <= 10000.0) {
            std::cout << "[Director] Approved '" << request.description 
                      << "' ($" << request.amount << ").\n";
        } else {
            Approver::processRequest(request); // Forward up the chain
        }
    }
};

// Client Code
int main() {
    // Build the chain of responsibility
    auto lead = std::make_shared<TeamLead>();
    auto manager = std::make_shared<DepartmentManager>();
    auto director = std::make_shared<Director>();

    lead->setNext(manager);
    manager->setNext(director);

    // Send requests into the start of the chain
    lead->processRequest({"Mechanical Keyboard", 150.0});
    lead->processRequest({"Developer Laptop", 2200.0});
    lead->processRequest({"Cloud Server Cluster", 8500.0});
    lead->processRequest({"Company Jet", 500000.0});

    return 0;
}
