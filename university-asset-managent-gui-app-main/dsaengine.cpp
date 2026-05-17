#include "dsaengine.h"

DSAEngine::DSAEngine() {}

// ════════════════════════════════════════════════════════
//  STACK OPERATIONS (LIFO — Last In First Out)
// ════════════════════════════════════════════════════════

void DSAEngine::pushUndo(const AssetSnapshot &snap)
{
    // Limit stack size to MAX_STACK_SIZE
    if ((int)m_undoStack.size() >= MAX_STACK_SIZE) {
        // Remove bottom element by copying to temp
        std::stack<AssetSnapshot> temp;
        while (m_undoStack.size() > 1)
        { temp.push(m_undoStack.top()); m_undoStack.pop(); }
        m_undoStack.pop(); // remove oldest
        while (!temp.empty())
        { m_undoStack.push(temp.top()); temp.pop(); }
    }
    m_undoStack.push(snap);
}

bool DSAEngine::canUndo() const
{
    return !m_undoStack.empty();
}

AssetSnapshot DSAEngine::popUndo()
{
    AssetSnapshot snap = m_undoStack.top();
    m_undoStack.pop();
    return snap;
}

int DSAEngine::undoSize() const
{
    return (int)m_undoStack.size();
}

void DSAEngine::pushRedo(const AssetSnapshot &snap)
{
    m_redoStack.push(snap);
}

bool DSAEngine::canRedo() const
{
    return !m_redoStack.empty();
}

AssetSnapshot DSAEngine::popRedo()
{
    AssetSnapshot snap = m_redoStack.top();
    m_redoStack.pop();
    return snap;
}

int DSAEngine::redoSize() const
{
    return (int)m_redoStack.size();
}

void DSAEngine::clearRedo()
{
    while (!m_redoStack.empty())
        m_redoStack.pop();
}

// ════════════════════════════════════════════════════════
//  QUEUE OPERATIONS (FIFO — First In First Out)
// ════════════════════════════════════════════════════════

void DSAEngine::enqueueAction(const std::string &action)
{
    m_actionQueue.push(action);
}

std::string DSAEngine::dequeueAction()
{
    if (m_actionQueue.empty()) return "";
    std::string front = m_actionQueue.front();
    m_actionQueue.pop();
    return front;
}

bool DSAEngine::isQueueEmpty() const
{
    return m_actionQueue.empty();
}

int DSAEngine::queueSize() const
{
    return (int)m_actionQueue.size();
}

// ════════════════════════════════════════════════════════
//  BUBBLE SORT — O(n²)
//  Repeatedly swaps adjacent elements if out of order
// ════════════════════════════════════════════════════════

void DSAEngine::bubbleSortById(std::vector<AssetRecord> &assets)
{
    int n = (int)assets.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (assets[j].id > assets[j+1].id) {
                // Swap
                AssetRecord temp = assets[j];
                assets[j]        = assets[j+1];
                assets[j+1]      = temp;
            }
        }
    }
}

void DSAEngine::bubbleSortByValue(std::vector<AssetRecord> &assets)
{
    int n = (int)assets.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (assets[j].value > assets[j+1].value) {
                AssetRecord temp = assets[j];
                assets[j]        = assets[j+1];
                assets[j+1]      = temp;
            }
        }
    }
}

// ════════════════════════════════════════════════════════
//  SELECTION SORT — O(n²)
//  Finds minimum element and places it at correct position
// ════════════════════════════════════════════════════════

void DSAEngine::selectionSortByName(std::vector<AssetRecord> &assets)
{
    int n = (int)assets.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (assets[j].name < assets[minIdx].name)
                minIdx = j;
        }
        if (minIdx != i) {
            AssetRecord temp  = assets[i];
            assets[i]         = assets[minIdx];
            assets[minIdx]    = temp;
        }
    }
}

void DSAEngine::selectionSortByLocation(std::vector<AssetRecord> &assets)
{
    int n = (int)assets.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (assets[j].location < assets[minIdx].location)
                minIdx = j;
        }
        if (minIdx != i) {
            AssetRecord temp  = assets[i];
            assets[i]         = assets[minIdx];
            assets[minIdx]    = temp;
        }
    }
}

// ════════════════════════════════════════════════════════
//  STACK CONTENT INFO (for report screen)
// ════════════════════════════════════════════════════════

std::string DSAEngine::getUndoStackContents() const
{
    std::stack<AssetSnapshot> temp = m_undoStack;
    std::string result = "Undo Stack (top→bottom):\n";
    int i = 1;
    while (!temp.empty()) {
        AssetSnapshot s = temp.top(); temp.pop();
        std::string action = (s.action == ActionType::ADD_ASSET)    ? "ADD"
                             : (s.action == ActionType::DELETE_ASSET)  ? "DELETE"
                                                                      :                                           "EDIT";
        result += "  " + std::to_string(i++) + ". [" + action + "] " + s.assetName + "\n";
    }
    return result;
}

std::string DSAEngine::getRedoStackContents() const
{
    std::stack<AssetSnapshot> temp = m_redoStack;
    std::string result = "Redo Stack (top→bottom):\n";
    int i = 1;
    while (!temp.empty()) {
        AssetSnapshot s = temp.top(); temp.pop();
        std::string action = (s.action == ActionType::ADD_ASSET)    ? "ADD"
                             : (s.action == ActionType::DELETE_ASSET)  ? "DELETE"
                                                                      :                                           "EDIT";
        result += "  " + std::to_string(i++) + ". [" + action + "] " + s.assetName + "\n";
    }
    return result;
}