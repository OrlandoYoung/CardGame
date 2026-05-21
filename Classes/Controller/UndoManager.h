#pragma once

#include "../Model/OperationRecord.h"
#include <vector>
#include <functional>

class UndoManager {
public:
    typedef std::function<void(const OperationRecord&)> UndoCallback;

    UndoManager();

    void setCallbacks(UndoCallback onMatchUndo,
                      UndoCallback onReplaceUndo);

    void pushOperation(const OperationRecord& record);
    bool canUndo() const;
    OperationRecord undo();

    void clear();
    int getHistoryCount() const { return (int)_history.size(); }

private:
    std::vector<OperationRecord> _history;

    UndoCallback _onMatchUndo;
    UndoCallback _onReplaceUndo;
};
