#include <iostream>
#include <memory>
#include <string>

class VendingMachine;

class State {
public:
    virtual ~State() = default;
    virtual void selectTicket(VendingMachine&, const std::string&) = 0;
    virtual void insertMoney(VendingMachine&, double) = 0;
    virtual void cancel(VendingMachine&) = 0;
    virtual void dispense(VendingMachine&) = 0;
    virtual std::string name() const = 0;
};


class VendingMachine {
public:
    std::shared_ptr<State> idle;
    std::shared_ptr<State> waiting;
    std::shared_ptr<State> moneyReceived;
    std::shared_ptr<State> dispensed;
    std::shared_ptr<State> canceled;

    std::shared_ptr<State> state;

    std::string selectedTicket;
    double required = 0;
    double inserted = 0;

    VendingMachine();

    void setState(std::shared_ptr<State> s) { state = s; }
    void selectTicket(const std::string& t) { state->selectTicket(*this, t); }
    void insertMoney(double m) { state->insertMoney(*this, m); }
    void cancel() { state->cancel(*this); }
    void dispense() { state->dispense(*this); }
};

class IdleState : public State {
public:
    void selectTicket(VendingMachine& vm, const std::string& t) override {
        vm.selectedTicket = t;
        vm.required = 100; 
        vm.inserted = 0;
        std::cout << "[Idle] Выбран билет: " << t << "\n";
        vm.setState(vm.waiting);
    }
    void insertMoney(VendingMachine&, double) override { std::cout << "[Idle] Сначала выберите билет.\n"; }
    void cancel(VendingMachine&) override { std::cout << "[Idle] Отменять нечего.\n"; }
    void dispense(VendingMachine&) override { std::cout << "[Idle] Нечего выдавать.\n"; }
    std::string name() const override { return "Idle"; }
};

class WaitingState : public State {
public:
    void selectTicket(VendingMachine&, const std::string&) override {
        std::cout << "[Waiting] Билет уже выбран.\n";
    }
    void insertMoney(VendingMachine& vm, double m) override {
        vm.inserted += m;
        std::cout << "[Waiting] Внесено: " << vm.inserted << "\n";
        if (vm.inserted >= vm.required) {
            vm.setState(vm.moneyReceived);
        }
    }
    void cancel(VendingMachine& vm) override {
        std::cout << "[Waiting] Транзакция отменена.\n";
        vm.setState(vm.canceled);
    }
    void dispense(VendingMachine&) override {
        std::cout << "[Waiting] Недостаточно средств.\n";
    }
    std::string name() const override { return "WaitingForMoney"; }
};

class MoneyReceivedState : public State {
public:
    void selectTicket(VendingMachine&, const std::string&) override {
        std::cout << "[Money] Нельзя менять билет сейчас.\n";
    }
    void insertMoney(VendingMachine& vm, double m) override {
        vm.inserted += m;
        std::cout << "[Money] Добавлено: " << m << "\n";
    }
    void cancel(VendingMachine& vm) override {
        std::cout << "[Money] Покупка отменена.\n";
        vm.setState(vm.canceled);
    }
    void dispense(VendingMachine& vm) override {
        std::cout << "[Money] Билет выдан! Сдача: "
            << vm.inserted - vm.required << "\n";
        vm.setState(vm.dispensed);
        vm.setState(vm.idle); // Возврат в Idle
    }
    std::string name() const override { return "MoneyReceived"; }
};

class CanceledState : public State {
public:
    void selectTicket(VendingMachine&, const std::string&) override {
        std::cout << "[Canceled] Начните заново.\n";
    }
    void insertMoney(VendingMachine&, double) override {
        std::cout << "[Canceled] Деньги не принимаются.\n";
    }
    void cancel(VendingMachine&) override {
        std::cout << "[Canceled] Уже отменено.\n";
    }
    void dispense(VendingMachine&) override {
        std::cout << "[Canceled] Выдача невозможна.\n";
    }
    std::string name() const override { return "Canceled"; }
};

class DispensedState : public State {
public:
    void selectTicket(VendingMachine&, const std::string&) override {}
    void insertMoney(VendingMachine&, double) override {}
    void cancel(VendingMachine&) override {}
    void dispense(VendingMachine&) override {
        std::cout << "[Dispensed] Билет уже выдан.\n";
    }
    std::string name() const override { return "TicketDispensed"; }
};

VendingMachine::VendingMachine() {
    idle = std::make_shared<IdleState>();
    waiting = std::make_shared<WaitingState>();
    moneyReceived = std::make_shared<MoneyReceivedState>();
    dispensed = std::make_shared<DispensedState>();
    canceled = std::make_shared<CanceledState>();

    state = idle;
}

int main() {
    VendingMachine vm;

    std::cout << "=== Сценарий 1: Покупка ===\n";
    vm.selectTicket("One Ride");
    vm.insertMoney(50);
    vm.insertMoney(60);
    vm.dispense();

    std::cout << "\n=== Сценарий 2: Отмена ===\n";
    vm.selectTicket("One Ride");
    vm.insertMoney(20);
    vm.cancel();

    return 0;
}

