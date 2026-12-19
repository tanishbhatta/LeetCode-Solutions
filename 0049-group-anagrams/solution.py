class Solution(object):
    def groupAnagrams(self, strs):
        hash_fill = {}

        for st in strs:
            str_sort = "".join(sorted(st))

            if str_sort in hash_fill:
                hash_fill[str_sort].append(st)
            else:
                hash_fill[str_sort] = [st]

        return list(hash_fill.values())
