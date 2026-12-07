#pragma once
#include <stack>
#include <string>

using namespace std;

enum class ActionType_GX
{
    ADD,
    DELETE
};

struct UndoAction_GX
{
    ActionType_GX type;
    string name;
    string phone;
    string email;
};

// Wrapper around std::stack for O(1) push, pop, and empty checks.
class UndoStack_GX
{
private:
    stack<UndoAction_GX> actions;

public:
    void pushAdd(const string& name, const string& phone, const string& email)
    {
        actions.push({ActionType_GX::ADD, name, phone, email});
    }

    void pushDelete(const string& name, const string& phone, const string& email)
    {
        actions.push({ActionType_GX::DELETE, name, phone, email});
    }

    bool isEmpty() const
    {
        return actions.empty();
    }

    UndoAction_GX popAction()
    {
        UndoAction_GX topAction = actions.top();
        actions.pop();
        return topAction;
    }

    int getSize() const
    {
        return static_cast<int>(actions.size());
    }
};
