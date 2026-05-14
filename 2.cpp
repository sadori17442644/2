#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <map>
#include <string>
#include <sstream>

using namespace std;

// ============================================================
// БАЗОВЫЙ ИНТЕРФЕЙС КОМАНДЫ
// ============================================================
class Command {
public:
    virtual void execute() = 0;
    virtual void undo() { }  // По умолчанию пустая реализация
    virtual string getDescription() const { return "Command"; }
    virtual ~Command() {}
};

// ============================================================
// ПРИМЕР 1: ПУЛЬТ УПРАВЛЕНИЯ (ЛАМПА)
// ============================================================
class Light {
public:
    void turnOn() { cout << " Light ON" << endl; }
    void turnOff() { cout << " Light OFF" endl; }
};

class TurnOnCommand : public Command {
    Light* light;
public:
    TurnOnCommand(Light* l) : light(l) {}
    void execute() override { light->turnOn(); }
    string getDescription() const override { return "Turn Light ON"; }
};

class TurnOffCommand : public Command {
    Light* light;
public:
    TurnOffCommand(Light* l) : light(l) {}
    void execute() override { light->turnOff(); }
    string getDescription() const override { return "Turn Light OFF"; }
};

class TV {
public:
    void turnOn() { cout << " TV ON" << endl; }
    void turnOff() { cout << " TV OFF" << endl; }
};

class TurnTVOnCommand : public Command {
    TV* tv;
public:
    TurnTVOnCommand(TV* t) : tv(t) {}
    void execute() override { tv->turnOn(); }
    string getDescription() const override { return "Turn TV ON"; }
};

class RemoteControl {
    Command* command;
public:
    void setCommand(Command* c) { command = c; }
    void pressButton() { if (command) command->execute(); }
};

// ============================================================
// ПРИМЕР 2: УПРАВЛЕНИЕ ПЕРСОНАЖЕМ
// ============================================================
class Player {
    int x, y;
    string name;
public:
    Player(const string& n) : name(n), x(0), y(0) {}
    
    void moveUp() { y++; cout << name << " moved UP. Position: (" << x << ", " << y << ")" << endl; }
    void moveDown() { y--; cout << name << " moved DOWN. Position: (" << x << ", " << y << ")" << endl; }
    void moveLeft() { x--; cout << name << " moved LEFT. Position: (" << x << ", " << y << ")" << endl; }
    void moveRight() { x++; cout << name << " moved RIGHT. Position: (" << x << ", " << y << ")" << endl; }
    void jump() { cout << name << " JUMPS!" << endl; }
};

class MoveUpCommand : public Command {
    Player* player;
public:
    MoveUpCommand(Player* p) : player(p) {}
    void execute() override { player->moveUp(); }
    string getDescription() const override { return "Move Up"; }
};

class MoveDownCommand : public Command {
    Player* player;
public:
    MoveDownCommand(Player* p) : player(p) {}
    void execute() override { player->moveDown(); }
    string getDescription() const override { return "Move Down"; }
};

class MoveLeftCommand : public Command {
    Player* player;
public:
    MoveLeftCommand(Player* p) : player(p) {}
    void execute() override { player->moveLeft(); }
    string getDescription() const override { return "Move Left"; }
};

class MoveRightCommand : public Command {
    Player* player;
public:
    MoveRightCommand(Player* p) : player(p) {}
    void execute() override { player->moveRight(); }
    string getDescription() const override { return "Move Right"; }
};

class JumpCommand : public Command {
    Player* player;
public:
    JumpCommand(Player* p) : player(p) {}
    void execute() override { player->jump(); }
    string getDescription() const override { return "Jump"; }
};

class InputHandler {
    Command* buttonW = nullptr;
    Command* buttonS = nullptr;
    Command* buttonA = nullptr;
    Command* buttonD = nullptr;
    Command* buttonSpace = nullptr;
public:
    void setW(Command* cmd) { buttonW = cmd; }
    void setS(Command* cmd) { buttonS = cmd; }
    void setA(Command* cmd) { buttonA = cmd; }
    void setD(Command* cmd) { buttonD = cmd; }
    void setSpace(Command* cmd) { buttonSpace = cmd; }
    
    void pressW() { if (buttonW) buttonW->execute(); }
    void pressS() { if (buttonS) buttonS->execute(); }
    void pressA() { if (buttonA) buttonA->execute(); }
    void pressD() { if (buttonD) buttonD->execute(); }
    void pressSpace() { if (buttonSpace) buttonSpace->execute(); }
};

// ============================================================
// ПРИМЕР 3: RPG ПЕРСОНАЖ (АТАКА, ЛЕЧЕНИЕ, ЗАЩИТА)
// ============================================================
class Hero {
    string name;
    int hp;
    int maxHp;
    int mana;
public:
    Hero(const string& n) : name(n), hp(100), maxHp(100), mana(50) {}
    
    void attack() { cout << "  " << name << " attacks enemy! (Damage: 25)" << endl; }
    void heal() {
        if (mana >= 10) {
            hp += 20;
            if (hp > maxHp) hp = maxHp;
            mana -= 10;
            cout << " " << name << " heals! HP: " << hp << ", Mana: " << mana << endl;
        } else {
            cout << " Not enough mana to heal!" << endl;
        }
    }
    void defend() { cout << " " << name << " defends! Damage reduced by 50%" << endl; }
    void useSpecial() {
        if (mana >= 25) {
            mana -= 25;
            cout << " " << name << " uses SPECIAL ATTACK! Massive damage!" << endl;
        } else {
            cout << " Not enough mana for special attack!" << endl;
        }
    }
};

class AttackCommand : public Command {
    Hero* hero;
public:
    AttackCommand(Hero* h) : hero(h) {}
    void execute() override { hero->attack(); }
    string getDescription() const override { return "Attack"; }
};

class HealCommand : public Command {
    Hero* hero;
public:
    HealCommand(Hero* h) : hero(h) {}
    void execute() override { hero->heal(); }
    string getDescription() const override { return "Heal"; }
};

class DefendCommand : public Command {
    Hero* hero;
public:
    DefendCommand(Hero* h) : hero(h) {}
    void execute() override { hero->defend(); }
    string getDescription() const override { return "Defend"; }
};

class SpecialCommand : public Command {
    Hero* hero;
public:
    SpecialCommand(Hero* h) : hero(h) {}
    void execute() override { hero->useSpecial(); }
    string getDescription() const override { return "Special Attack"; }
};

class CommandHistory {
    vector<Command*> history;
public:
    void push(Command* cmd) {
        history.push_back(cmd);
        cout << "[History] Added: " << cmd->getDescription() << endl;
    }
    void showHistory() const {
        cout << "\n=== Command History ===" << endl;
        for (size_t i = 0; i < history.size(); i++)
            cout << "  " << (i + 1) << ". " << history[i]->getDescription() << endl;
    }
};

class GameController {
    Command* buttonA = nullptr;
    Command* buttonB = nullptr;
    Command* buttonX = nullptr;
    Command* buttonY = nullptr;
    CommandHistory* history = nullptr;
public:
    GameController(CommandHistory* h) : history(h) {}
    void setButtons(Command* a, Command* b, Command* x, Command* y) {
        buttonA = a; buttonB = b; buttonX = x; buttonY = y;
    }
    void pressA() { if (buttonA) { buttonA->execute(); if (history) history->push(buttonA); } }
    void pressB() { if (buttonB) { buttonB->execute(); if (history) history->push(buttonB); } }
    void pressX() { if (buttonX) { buttonX->execute(); if (history) history->push(buttonX); } }
    void pressY() { if (buttonY) { buttonY->execute(); if (history) history->push(buttonY); } }
};

// ============================================================
// ПРИМЕР 4: ОЧЕРЕДЬ КОМАНД И МАКРОСЫ
// ============================================================
class FileSystem {
public:
    void createFile(const string& name) { cout << " Created file: " << name << endl; }
    void writeFile(const string& name, const string& content) { cout << " Writing to " << name << ": " << content << endl; }
    void deleteFile(const string& name) { cout << " Deleted file: " << name << endl; }
    void compressFile(const string& name) { cout << " Compressed file: " << name << ".zip" << endl; }
};

class CreateFileCommand : public Command {
    FileSystem* fs;
    string filename;
public:
    CreateFileCommand(FileSystem* f, const string& name) : fs(f), filename(name) {}
    void execute() override { fs->createFile(filename); }
    string getDescription() const override { return "Create " + filename; }
};

class WriteFileCommand : public Command {
    FileSystem* fs;
    string filename;
    string content;
public:
    WriteFileCommand(FileSystem* f, const string& name, const string& c) : fs(f), filename(name), content(c) {}
    void execute() override { fs->writeFile(filename, content); }
    string getDescription() const override { return "Write to " + filename; }
};

class CompressFileCommand : public Command {
    FileSystem* fs;
    string filename;
public:
    CompressFileCommand(FileSystem* f, const string& name) : fs(f), filename(name) {}
    void execute() override { fs->compressFile(filename); }
    string getDescription() const override { return "Compress " + filename; }
};

class MacroCommand : public Command {
    vector<Command*> commands;
public:
    void addCommand(Command* cmd) { commands.push_back(cmd); }
    void execute() override {
        cout << "\n=== Executing Macro (" << commands.size() << " commands) ===" << endl;
        for (Command* cmd : commands) cmd->execute();
    }
    string getDescription() const override { return "Macro (" + to_string(commands.size()) + " commands)"; }
};

class TaskQueue {
    queue<Command*> tasks;
public:
    void addTask(Command* cmd) {
        tasks.push(cmd);
        cout << " Task added: " << cmd->getDescription() << endl;
    }
    void processAll() {
        cout << "\n=== Processing Task Queue (" << tasks.size() << " tasks) ===" << endl;
        while (!tasks.empty()) {
            tasks.front()->execute();
            tasks.pop();
        }
    }
};

// ============================================================
// ПРИМЕР 5: UNDO/REDO
// ============================================================
class TextEditor {
    string content;
public:
    void insertText(const string& text, int position) {
        content.insert(position, text);
        cout << "Inserted: \"" << text << "\" at pos " << position << " -> \"" << content << "\"" << endl;
    }
    void deleteText(int position, int length) {
        string deleted = content.substr(position, length);
        content.erase(position, length);
        cout << "Deleted: \"" << deleted << "\" at pos " << position << " -> \"" << content << "\"" << endl;
    }
    string getContent() const { return content; }
};

class InsertCommand : public Command {
    TextEditor* editor;
    string text;
    int position;
public:
    InsertCommand(TextEditor* e, const string& t, int p) : editor(e), text(t), position(p) {}
    void execute() override { editor->insertText(text, position); }
    void undo() override { editor->deleteText(position, text.length()); }
    string getDescription() const override { return "Insert \"" + text + "\" at " + to_string(position); }
};

class DeleteCommand : public Command {
    TextEditor* editor;
    string deletedText;
    int position;
    int length;
public:
    DeleteCommand(TextEditor* e, int p, int l) : editor(e), position(p), length(l) {
        deletedText = editor->getContent().substr(position, length);
    }
    void execute() override { editor->deleteText(position, length); }
    void undo() override { editor->insertText(deletedText, position); }
    string getDescription() const override { return "Delete " + to_string(length) + " chars at " + to_string(position); }
};

class UndoManager {
    stack<Command*> undoStack;
    stack<Command*> redoStack;
public:
    void executeCommand(Command* cmd) {
        cmd->execute();
        undoStack.push(cmd);
        while (!redoStack.empty()) {
            delete redoStack.top();
            redoStack.pop();
        }
    }
    void undo() {
        if (undoStack.empty()) { cout << " Nothing to undo!" << endl; return; }
        Command* cmd = undoStack.top();
        undoStack.pop();
        cmd->undo();
        redoStack.push(cmd);
        cout << " Undo: " << cmd->getDescription() << endl;
    }
    void redo() {
        if (redoStack.empty()) { cout << " Nothing to redo!" << endl; return; }
        Command* cmd = redoStack.top();
        redoStack.pop();
        cmd->execute();
        undoStack.push(cmd);
        cout << " Redo: " << cmd->getDescription() << endl;
    }
};

// ============================================================
// ПРИМЕР 6: ТРАНЗАКЦИИ
// ============================================================
class BankAccount {
    int id;
    double balance;
public:
    BankAccount(int i, double b) : id(i), balance(b) {}
    bool withdraw(double amount) {
        if (balance >= amount) {
            balance -= amount;
            cout << " Account " << id << ": Withdrew " << amount << ", balance: " << balance << endl;
            return true;
        }
        cout << " Account " << id << ": Insufficient funds! Need " << amount << ", have " << balance << endl;
        return false;
    }
    void deposit(double amount) {
        balance += amount;
        cout << "Account " << id << ": Deposited " << amount << ", balance: " << balance << endl;
    }
    double getBalance() const { return balance; }
    int getId() const { return id; }
};

class TransferCommand : public Command {
    BankAccount* from;
    BankAccount* to;
    double amount;
    bool completed;
public:
    TransferCommand(BankAccount* f, BankAccount* t, double a) : from(f), to(t), amount(a), completed(false) {}
    void execute() override {
        cout << " Transfer " << amount << " from Account " << from->getId() << " to Account " << to->getId() << endl;
        if (from->withdraw(amount)) {
            to->deposit(amount);
            completed = true;
            cout << " Transfer completed" << endl;
        } else {
            completed = false;
            cout << "Transfer failed!" << endl;
        }
    }
    void undo() override {
        if (completed) {
            cout << " Undoing transfer..." << endl;
            to->withdraw(amount);
            from->deposit(amount);
            completed = false;
        }
    }
    string getDescription() const override { return "Transfer " + to_string(amount); }
};

class Transaction {
    vector<Command*> commands;
public:
    void addCommand(Command* cmd) { commands.push_back(cmd); }
    void execute() {
        cout << "\n=== Starting Transaction ===" << endl;
        for (Command* cmd : commands) {
            cmd->execute();
        }
        cout << " Transaction completed!" << endl;
    }
    void rollback() {
        cout << " Rolling back transaction..." << endl;
        for (int i = commands.size() - 1; i >= 0; i--)
            commands[i]->undo();
    }
};

// ============================================================
// ДЕМОНСТРАЦИЯ ВСЕХ ПРИМЕРОВ
// ============================================================
void showMenu() {
    cout << "\n==================================================" << endl;
    cout << "   ПАТТЕРН COMMAND - ДЕМОНСТРАЦИЯ ПРИМЕРОВ" << endl;
    cout << "==================================================" << endl;
    cout << "1. Пульт управления (лампа, TV)" << endl;
    cout << "2. Управление персонажем (движение)" << endl;
    cout << "3. RPG персонаж (атака, лечение, защита) + История" << endl;
    cout << "4. Очередь команд и макросы (файловая система)" << endl;
    cout << "5. Undo/Redo (текстовый редактор)" << endl;
    cout << "6. Транзакции (банковские переводы)" << endl;
    cout << "0. Выход" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "Выберите пример: ";
}

int main() {
    int choice;
    
    do {
        showMenu();
        cin >> choice;
        
        switch (choice) {
            case 1: {
                cout << "\n=== ПРИМЕР 1: Пульт управления ===\n" << endl;
                Light lamp;
                TV tv;
                
                TurnOnCommand turnOn(&lamp);
                TurnOffCommand turnOff(&lamp);
                TurnTVOnCommand turnTVOn(&tv);
                
                RemoteControl remote;
                
                cout << "Управляем лампой:" << endl;
                remote.setCommand(&turnOn);
                remote.pressButton();
                remote.setCommand(&turnOff);
                remote.pressButton();
                
                cout << "\nУправляем телевизором (тем же пультом):" << endl;
                remote.setCommand(&turnTVOn);
                remote.pressButton();
                break;
            }
            
            case 2: {
                cout << "\n=== ПРИМЕР 2: Управление персонажем ===\n" << endl;
                Player hero("Hero");
                Player villain("Villain");
                
                MoveUpCommand upHero(&hero);
                MoveDownCommand downHero(&hero);
                MoveLeftCommand leftHero(&hero);
                MoveRightCommand rightHero(&hero);
                JumpCommand jumpHero(&hero);
                
                InputHandler input;
                input.setW(&upHero);
                input.setS(&downHero);
                input.setA(&leftHero);
                input.setD(&rightHero);
                input.setSpace(&jumpHero);
                
                cout << "Управление героем (WASD + Space):" << endl;
                input.pressW();
                input.pressD();
                input.pressD();
                input.pressS();
                input.pressSpace();
                break;
            }
            
            case 3: {
                cout << "\n=== ПРИМЕР 3: RPG персонаж + История ===\n" << endl;
                Hero hero("Aragorn");
                CommandHistory history;
                
                AttackCommand attack(&hero);
                HealCommand heal(&hero);
                DefendCommand defend(&hero);
                SpecialCommand special(&hero);
                
                GameController controller(&history);
                controller.setButtons(&attack, &heal, &defend, &special);
                
                cout << "Выполняем действия:" << endl;
                controller.pressA();  // Атака
                controller.pressY();  // Специальная атака
                controller.pressB();  // Лечение
                controller.pressX();  // Защита
                
                history.showHistory();
                break;
            }
            
            case 4: {
                cout << "\n=== ПРИМЕР 4: Очередь команд и макросы ===\n" << endl;
                FileSystem fs;
                
                CreateFileCommand create(&fs, "data.txt");
                WriteFileCommand write(&fs, "data.txt", "Hello World!");
                CompressFileCommand compress(&fs, "data.txt");
                
                MacroCommand macro;
                macro.addCommand(&create);
                macro.addCommand(&write);
                macro.addCommand(&compress);
                macro.execute();
                
                TaskQueue queue;
                queue.addTask(&create);
                queue.addTask(&write);
                queue.processAll();
                break;
            }
            
            case 5: {
                cout << "\n=== ПРИМЕР 5: Undo/Redo ===\n" << endl;
                TextEditor editor;
                UndoManager undoManager;
                
                InsertCommand cmd1(&editor, "Hello", 0);
                InsertCommand cmd2(&editor, " World", 5);
                InsertCommand cmd3(&editor, "!!!", 11);
                
                cout << "Исходное содержимое: \"" << editor.getContent() << "\"\n" << endl;
                
                undoManager.executeCommand(&cmd1);
                undoManager.executeCommand(&cmd2);
                undoManager.executeCommand(&cmd3);
                
                cout << "\nТекущий текст: \"" << editor.getContent() << "\"\n" << endl;
                cout << "Отмена действий:" << endl;
                undoManager.undo();
                undoManager.undo();
                undoManager.undo();
                
                cout << "\nТекст после отмены: \"" << editor.getContent() << "\"\n" << endl;
                cout << "Повтор действий:" << endl;
                undoManager.redo();
                undoManager.redo();
                
                cout << "\nТекст после повтора: \"" << editor.getContent() << "\"" << endl;
                break;
            }
            
            case 6: {
                cout << "\n=== ПРИМЕР 6: Транзакции ===\n" << endl;
                BankAccount acc1(1, 1000);
                BankAccount acc2(2, 500);
                BankAccount acc3(3, 200);
                
                cout << "Начальное состояние:" << endl;
                cout << "Account 1: " << acc1.getBalance() << endl;
                cout << "Account 2: " << acc2.getBalance() << endl;
                cout << "Account 3: " << acc3.getBalance() << endl;
                
                Transaction tx;
                tx.addCommand(new TransferCommand(&acc1, &acc2, 200));
                tx.addCommand(new TransferCommand(&acc2, &acc3, 150));
                tx.execute();
                
                cout << "\nПосле транзакции:" << endl;
                cout << "Account 1: " << acc1.getBalance() << endl;
                cout << "Account 2: " << acc2.getBalance() << endl;
                cout << "Account 3: " << acc3.getBalance() << endl;
                break;
            }
            
            case 0:
                cout << "\nВыход из программы..." << endl;
                break;
                
            default:
                cout << "\n Неверный выбор! Попробуйте снова." << endl;
                break;
        }
        
        if (choice != 0) {
            cout << "\n Нажмите Enter для продолжения...";
            cin.ignore();
            cin.get();
        }
        
    } while (choice != 0);
    
    return 0;
}
