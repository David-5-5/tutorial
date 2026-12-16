from collections import defaultdict

class SQL:

    def __init__(self, names: list[str], columns: list[int]):
        self.tables = {}
        for name, column in zip(names, columns):
            self.tables[name] = [0, column]
        self.values = defaultdict(dict)

    def ins(self, name: str, row: list[str]) -> bool:
        if name not in self.tables or self.tables[name][1] != len(row): return False
        self.tables[name][0] += 1
        rowId = self.tables[name][0]
        self.values[name][rowId] = row

        return True

    def rmv(self, name: str, rowId: int) -> None:
        if name not in self.values or rowId not in self.values[name]:return
        del self.values[name][rowId]

    def sel(self, name: str, rowId: int, columnId: int) -> str:
        if name not in self.values or rowId not in self.values[name] or columnId> len(self.values[name][rowId]):
            return "<null>"
        return self.values[name][rowId][columnId-1]

    def exp(self, name: str) -> list[str]:
        ans = []
        if name not in self.values:
            return []
        for rowId, row in self.values[name].items():
            ans.append(str(rowId) + "," + ",".join(row))
        return ans


# Your SQL object will be instantiated and called as such:
# obj = SQL(names, columns)
# param_1 = obj.ins(name,row)
# obj.rmv(name,rowId)
# param_3 = obj.sel(name,rowId,columnId)
# param_4 = obj.exp(name)