#include <string>
#include <vector>

class Order {
public:
    std::vector<std::string> items;
    double total = 0.0;
    std::string paymentType; // "credit_card", "paypal", "crypto"

    void calculateTotal() {
        // sums up item prices into total
    }

    void processPayment() {
        if (paymentType == "credit_card") {
            // charge credit card via Stripe SDK
        }
        else if (paymentType == "paypal") {
            // charge via PayPal SDK
        }
        else if (paymentType == "crypto") {
            // charge via crypto wallet API
        }
    }

    void saveToDatabase() {
        // raw SQL insert via some DB connection object
    }

    void sendConfirmationEmail() {
        // SMTP logic, e.g. using a socket or libcurl
    }

    void printInvoice() {
        // formats and writes a PDF invoice to disk
    }
};


/***********************Solution********************/
//1. Breaking up responsibilities(SRP)
//
//Order becomes a plain data holder.Calculation, payment, persistence, notification, and invoicing each get their own class.

#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <iostream>

// --- Order: just data (SRP) ---
struct Item {
    std::string name;
    double price;
};

class Order {
public:
    std::vector<Item> items;

    double calculateTotal() const {
        double total = 0.0;
        for (const auto& item : items) total += item.price;
        return total;
    }
};

//2. Payment abstraction (OCP + LSP + DIP)
// --- Abstract payment interface (DIP: Order/OrderService depends on this, not on concrete gateways) ---
class IPaymentGateway {
public:
    virtual ~IPaymentGateway() = default;
    // Contract: returns true on success, false on decline.
    // Never throws for "declined" — only for genuine system/connectivity errors.
    // (This contract matters for LSP — see note below.)
    virtual bool pay(double amount) = 0;
};

// --- Concrete implementations (OCP: adding a new one means adding a class, not editing existing code) ---
class CreditCardPayment : public IPaymentGateway {
public:
    bool pay(double amount) override {
        // charge via Stripe SDK
        std::cout << "Charged $" << amount << " to credit card\n";
        return true;
    }
};

class PayPalPayment : public IPaymentGateway {
public:
    bool pay(double amount) override {
        // charge via PayPal SDK
        std::cout << "Charged $" << amount << " via PayPal\n";
        return true;
    }
};

class CryptoPayment : public IPaymentGateway {
public:
    bool pay(double amount) override {
        // charge via crypto wallet API
        std::cout << "Charged $" << amount << " via crypto\n";
        return true;
    }
};

// Adding bank transfer later requires ZERO changes above this line — just:
class BankTransferPayment : public IPaymentGateway {
public:
    bool pay(double amount) override {
        std::cout << "Charged $" << amount << " via bank transfer\n";
        return true;
    }
};

//3. Segregated interfaces (ISP)

// --- Small, focused interfaces instead of one fat interface (ISP) ---
class IRepository {
public:
    virtual ~IRepository() = default;
    virtual void save(const Order& order) = 0;
};

class INotifier {
public:
    virtual ~INotifier() = default;
    virtual void sendConfirmation(const Order& order) = 0;
};

class IInvoicePrinter {
public:
    virtual ~IInvoicePrinter() = default;
    virtual void print(const Order& order) = 0;
};


//Concrete implementations of the small interfaces
class MySQLRepository : public IRepository {
public:
    void save(const Order& order) override {
        // SQL insert logic
        std::cout << "Order saved to MySQL\n";
    }
};

class SmtpNotifier : public INotifier {
public:
    void sendConfirmation(const Order& order) override {
        // SMTP logic
        std::cout << "Confirmation email sent\n";
    }
};

class PdfInvoicePrinter : public IInvoicePrinter {
public:
    void print(const Order& order) override {
        // format + write PDF
        std::cout << "Invoice PDF generated\n";
    }
};

//Wiring it together with dependency injection(DIP)
// --- OrderService depends only on abstractions, injected via constructor (DIP) ---
class OrderService {
public:
    OrderService(std::unique_ptr<IPaymentGateway> paymentGateway,
        std::unique_ptr<IRepository> repository,
        std::unique_ptr<INotifier> notifier,
        std::unique_ptr<IInvoicePrinter> invoicePrinter)
        : paymentGateway_(std::move(paymentGateway)),
        repository_(std::move(repository)),
        notifier_(std::move(notifier)),
        invoicePrinter_(std::move(invoicePrinter)) {
    }

    void process(const Order& order) {
        double total = order.calculateTotal();

        if (!paymentGateway_->pay(total)) {
            std::cout << "Payment declined.\n";
            return;
        }

        repository_->save(order);
        notifier_->sendConfirmation(order);
        invoicePrinter_->print(order);
    }

private:
    std::unique_ptr<IPaymentGateway> paymentGateway_;
    std::unique_ptr<IRepository> repository_;
    std::unique_ptr<INotifier> notifier_;
    std::unique_ptr<IInvoicePrinter> invoicePrinter_;
};

int main() {
    Order order;
    order.items = { {"Book", 20.0}, {"Pen", 2.5} };

    OrderService service(
        std::make_unique<CreditCardPayment>(),
        std::make_unique<MySQLRepository>(),
        std::make_unique<SmtpNotifier>(),
        std::make_unique<PdfInvoicePrinter>()
    );

    service.process(order);
    return 0;
}