#ifndef COMMANDMANAGER_H
#define COMMANDMANAGER_H

#include <stack>
#include <memory>
#include "Command.h"

class CommandManager {
public:
    void execute(std::unique_ptr<Command> cmd) {
        cmd->redo();
        undoStack.push(std::move(cmd));
        while (!redoStack.empty()) redoStack.pop();
    }

    void undo() {
        if (!undoStack.empty()) {
            auto &cmd = undoStack.top();
            cmd->undo();
            redoStack.push(std::move(undoStack.top()));
            undoStack.pop();
        }
    }

    void redo() {
        if (!redoStack.empty()) {
            auto &cmd = redoStack.top();
            cmd->redo();
            undoStack.push(std::move(redoStack.top()));
            redoStack.pop();
        }
    }

private:
    std::stack<std::unique_ptr<Command>> undoStack;
    std::stack<std::unique_ptr<Command>> redoStack;
};

#endif // COMMANDMANAGER_H
