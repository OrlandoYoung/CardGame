#pragma once

#include "CardData.h"
#include <vector>

enum class OperationType {
    FLIP_CARD,
    MATCH_CARD,
    REPLACE_BOTTOM
};

struct OperationRecord {
    OperationType type;

    // For FLIP_CARD: which card was flipped in main area
    int flipCardIndex;
    int flipCardRow;
    int flipCardCol;

    // For MATCH_CARD: which main area card matched with which bottom card
    int matchCardIndex;
    int matchCardSlot;
    int matchBottomCardIndex;
    CardZone matchBottomOldZone;

    // For REPLACE_BOTTOM: old and new bottom card
    int replaceOldBottomIndex;
    int replaceNewBottomIndex;

    static OperationRecord createFlipRecord(int cardIdx, int row, int col) {
        OperationRecord rec;
        rec.type = OperationType::FLIP_CARD;
        rec.flipCardIndex = cardIdx;
        rec.flipCardRow = row;
        rec.flipCardCol = col;
        return rec;
    }

    static OperationRecord createMatchRecord(int cardIdx, int slot,
                                              int bottomIdx, CardZone bottomOldZone) {
        OperationRecord rec;
        rec.type = OperationType::MATCH_CARD;
        rec.matchCardIndex = cardIdx;
        rec.matchCardSlot = slot;
        rec.matchBottomCardIndex = bottomIdx;
        rec.matchBottomOldZone = bottomOldZone;
        return rec;
    }

    static OperationRecord createReplaceRecord(int oldBottomIdx, int newBottomIdx) {
        OperationRecord rec;
        rec.type = OperationType::REPLACE_BOTTOM;
        rec.replaceOldBottomIndex = oldBottomIdx;
        rec.replaceNewBottomIndex = newBottomIdx;
        return rec;
    }
};
