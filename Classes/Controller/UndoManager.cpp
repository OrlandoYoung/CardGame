#include "UndoManager.h"

UndoManager::UndoManager() {}

void UndoManager::setCallbacks(UndoCallback onMatchUndo,
                                UndoCallback onReplaceUndo)
{
    _onMatchUndo = onMatchUndo;
    _onReplaceUndo = onReplaceUndo;
}

void UndoManager::pushOperation(const OperationRecord& record) {
    _history.push_back(record);
}

bool UndoManager::canUndo() const {
    return !_history.empty();
}

OperationRecord UndoManager::undo() {
    OperationRecord record = _history.back();
    _history.pop_back();

    switch (record.type) {
        case OperationType::MATCH_CARD:
            if (_onMatchUndo) _onMatchUndo(record);
            break;
        case OperationType::REPLACE_BOTTOM:
            if (_onReplaceUndo) _onReplaceUndo(record);
            break;
        default:
            break;
    }

    return record;
}

void UndoManager::clear() {
    _history.clear();
}
