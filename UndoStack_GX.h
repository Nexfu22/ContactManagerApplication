#pragma once
#include <stack>
#include <string>
#include <vector>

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

// Wrapper around std::stack. Push, pop, and empty checks are O(1).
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

    // After a contact is updated, its newest ADD record must follow the new data,
    // otherwise Undo would look for the old phone number.
    // Time Complexity: O(S), where S is the stack size (not part of the O(1) undo itself).
    void updateLatestAdd(const string& oldPhone, const string& name,
                         const string& phone, const string& email)
    {
        vector<UndoAction_GX> popped;

        while (!actions.empty())
        {
            UndoAction_GX action = actions.top();
            actions.pop();

            if (action.phone == oldPhone)
            {
                if (action.type == ActionType_GX::ADD)
                {
                    action.name = name;
                    action.phone = phone;
                    action.email = email;
                }
                popped.push_back(action);
                break;
            }
            popped.push_back(action);
        }

        for (auto it = popped.rbegin(); it != popped.rend(); ++it)
            actions.push(*it);
    }
};
