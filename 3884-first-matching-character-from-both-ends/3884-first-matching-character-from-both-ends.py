class Solution:
    def firstMatchingIndex(self, s: str) -> int:
        limit = (len(s) + 1) // 2
        for i in range(limit):
            if s[i] == s[len(s) - 1 - i]:
                return i
        return -1