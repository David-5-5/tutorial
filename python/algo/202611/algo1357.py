from collections import defaultdict


class Cashier:

    def __init__(self, n: int, discount: int, products: list[int], prices: list[int]):
        self.n = n
        self.inc = 0
        self.discount = discount
        self.prices = defaultdict(int)
        for prd, price in zip(products, prices):
            self.prices[prd] = price

    def getBill(self, product: list[int], amount: list[int]) -> float:
        self.inc += 1
        bill = 0.0
        for prd, cnt in zip(product, amount):
            bill += self.prices[prd] * cnt
        
        if self.inc % self.n == 0:
            bill -= bill * self.discount / 100
        return bill


# Your Cashier object will be instantiated and called as such:
# obj = Cashier(n, discount, products, prices)
# param_1 = obj.getBill(product,amount)