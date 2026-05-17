#pragma once
#include <vector>
#include <stack>
#include <queue>
#include <string>

struct AssetRecord {
    int id;
    std::string name;
    std::string category;
    std::string condition;
    std::string serialNumber;
    double value;
    std::string location;
};

enum class ActionType { ADD_ASSET, DELETE_ASSET, EDIT_ASSET };


struct AssetSnapshot {
    int assetId = 0;

    std::string assetName;
    std::string category;
    std::string subcategory;
    std::string condition;
    std::string serialNumber;

    double purchaseValue = 0;

    // for redo edit later
    std::string newAssetName;
    std::string newCategory;
    std::string newSubcategory;
    std::string newCondition;
    std::string newSerialNumber;
    double newPurchaseValue = 0;

    ActionType action = ActionType::ADD_ASSET;
};
class DSAEngine {
public:
    static const int MAX_STACK_SIZE = 20;

    DSAEngine();

    // Stack operations
    void pushUndo(const AssetSnapshot &snap);
    AssetSnapshot popUndo();
    bool canUndo() const;
    int undoSize() const;

    void pushRedo(const AssetSnapshot &snap);
    AssetSnapshot popRedo();
    bool canRedo() const;
    int redoSize() const;
    void clearRedo();

    // Queue operations
    void enqueueAction(const std::string &action);
    std::string dequeueAction();
    bool isQueueEmpty() const;
    int queueSize() const;

    // Sorting
    void bubbleSortById(std::vector<AssetRecord> &assets);
    void bubbleSortByValue(std::vector<AssetRecord> &assets);
    void selectionSortByName(std::vector<AssetRecord> &assets);
    void selectionSortByLocation(std::vector<AssetRecord> &assets);

    // Info
    std::string getUndoStackContents() const;
    std::string getRedoStackContents() const;

    // Keep hasActions for compatibility
    bool hasActions() const { return !m_actionQueue.empty(); }

private:
    std::stack<AssetSnapshot> m_undoStack;
    std::stack<AssetSnapshot> m_redoStack;
    std::queue<std::string>   m_actionQueue;
};