class Solution(object):
    def isAnagram(self, s, t):
        flag = False
        checks = {}
        checkt = {}

        for i in s:
            if i in checks:
                checks[i] += 1
            else:
                checks[i] = 0

        for j in t:
            if j in checkt:
                checkt[j] += 1
            else:
                checkt[j] = 0

        if checks == checkt:
            flag = True

        return flag
