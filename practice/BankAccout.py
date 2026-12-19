class BankAccout:
    def __init__(self,owner,balance=0):
        self.owner=owner
        self.balance=balance

    def deposit(self,amount):
        self.balance+=amount

    def withdraw(self,amount):
        if amount>self.balance:
            print("余额不足")
        else:
            self.balance-=amount

    def show(self):
        print(self.owner,"余额:",self.balance)
acc=BankAccout("张三",100)
acc.deposit(50)
acc.withdraw(30)
acc.show()
acc.withdraw(500)