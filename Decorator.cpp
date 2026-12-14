#include <iostream>
#include <string>
#include <memory>

// Component Interface
class Notifier {
public:
    virtual ~Notifier() = default;
    virtual void send(const std::string& message) const = 0;
};

// Concrete Component
class EmailNotifier : public Notifier {
private:
    std::string emailAddress;

public:
    explicit EmailNotifier(std::string email) : emailAddress(std::move(email)) {}

    void send(const std::string& message) const override {
        std::cout << "[Email to " << emailAddress << "]: " << message << "\n";
    }
};

// Base Decorator
class NotifierDecorator : public Notifier {
protected:
    std::unique_ptr<Notifier> wrappedNotifier;

public:
    explicit NotifierDecorator(std::unique_ptr<Notifier> notifier)
        : wrappedNotifier(std::move(notifier)) {}

    void send(const std::string& message) const override {
        if (wrappedNotifier) {
            wrappedNotifier->send(message);
        }
    }
};

// Concrete Decorators
class SMSDecorator : public NotifierDecorator {
private:
    std::string phoneNumber;

public:
    SMSDecorator(std::unique_ptr<Notifier> notifier, std::string phone)
        : NotifierDecorator(std::move(notifier)), phoneNumber(std::move(phone)) {}

    void send(const std::string& message) const override {
        NotifierDecorator::send(message); // Delegate to the wrapped object first
        std::cout << "[SMS to " << phoneNumber << "]: " << message << "\n";
    }
};

class SlackDecorator : public NotifierDecorator {
private:
    std::string channel;

public:
    SlackDecorator(std::unique_ptr<Notifier> notifier, std::string slackChannel)
        : NotifierDecorator(std::move(notifier)), channel(std::move(slackChannel)) {}

    void send(const std::string& message) const override {
        NotifierDecorator::send(message); // Delegate to the wrapped object first
        std::cout << "[Slack #" << channel << "]: " << message << "\n";
    }
};

// Client Code: Works with any combination of decorators via the Notifier interface
void triggerAlert(const Notifier& notifier, const std::string& alertMsg) {
    notifier.send(alertMsg);
}

int main() {
    // Start with a basic Email notifier
    std::unique_ptr<Notifier> stack = std::make_unique<EmailNotifier>("admin@example.com");

    // Dynamically wrap it with SMS, and then wrap that with Slack
    stack = std::make_unique<SMSDecorator>(std::move(stack), "+1-555-0199");
    stack = std::make_unique<SlackDecorator>(std::move(stack), "server-alerts");

    triggerAlert(*stack, "Database CPU usage exceeded 90%!");

    return 0;
}
