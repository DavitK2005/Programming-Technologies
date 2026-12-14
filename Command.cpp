#include <iostream>
#include <string>
#include <vector>
#include <memory>

// Receiver
class TextDocument {
private:
    std::string content;

public:
    void append(const std::string& text) {
        content += text;
    }

    void eraseLast(size_t count) {
        if (count <= content.size()) {
            content.erase(content.size() - count);
        }
    }

    const std::string& getText() const {
        return content;
    }
};

// Command Interface
class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

// Concrete Command
class AppendTextCommand : public Command {
private:
    TextDocument& document;
    std::string textToAdd;

public:
    AppendTextCommand(TextDocument& doc, std::string text)
        : document(doc), textToAdd(std::move(text)) {}

    void execute() override {
        document.append(textToAdd);
    }

    void undo() override {
        document.eraseLast(textToAdd.size());
    }
};

// Invoker
class EditorInvoker {
private:
    std::vector<std::unique_ptr<Command>> history;

public:
    void executeCommand(std::unique_ptr<Command> cmd) {
        cmd->execute();
        history.push_back(std::move(cmd));
    }

    void undoLast() {
        if (!history.empty()) {
            history.back()->undo();
            history.pop_back();
        }
    }
};

// Client Code
int main() {
    TextDocument doc;
    EditorInvoker editor;

    editor.executeCommand(std::make_unique<AppendTextCommand>(doc, "Hello, "));
    editor.executeCommand(std::make_unique<AppendTextCommand>(doc, "C++ "));
    editor.executeCommand(std::make_unique<AppendTextCommand>(doc, "World!"));

    std::cout << "Current text: " << doc.getText() << "\n";

    // Undo the last two commands
    editor.undoLast();
    std::cout << "After 1st undo: " << doc.getText() << "\n";

    editor.undoLast();
    std::cout << "After 2nd undo: " << doc.getText() << "\n";

    return 0;
}
