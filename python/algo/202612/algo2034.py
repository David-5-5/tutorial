from sortedcontainers import SortedDict, SortedList


class StockPrice:

    def __init__(self):
        self.prices = SortedDict()        
        self.sPrice = SortedList()

    def update(self, timestamp: int, price: int) -> None:
        if timestamp in self.prices:
            self.sPrice.remove(self.prices[timestamp])
        self.prices[timestamp] = price
        self.sPrice.add(price)

    def current(self) -> int:
        return self.prices.peekitem(-1)[1]

    def maximum(self) -> int:
        return self.sPrice[-1]

    def minimum(self) -> int:
        return self.sPrice[0]


# Your StockPrice object will be instantiated and called as such:
# obj = StockPrice()
# obj.update(timestamp,price)
# param_2 = obj.current()
# param_3 = obj.maximum()
# param_4 = obj.minimum()