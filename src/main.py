

# # 1. initialize a hash map
# hashmap = {0 : 0, 2 : 3}
# # 2. insert a new (key, value) pair or update the value of existed key
# hashmap[1] = 1
# hashmap[1] = 2
# # 3. get the value of a key
# print("The value of key 1 is: " + str(hashmap[1]))
# # 4. delete a key
# del hashmap[2]
# # 5. check if a key is in the hash map
# if 2 not in hashmap:
#     print("Key 2 is not in the hash map.")
# # 6. both key and value can have different type in a hash map
# hashmap["pi"] = 3.1415
# # 7. get the size of the hash map
# print("The size of hash map is: " + str(len(hashmap)))
# # 8. iterate the hash map
# for key in hashmap:
#     print("(" + str(key) + "," + str(hashmap[key]) + ")", end=" ")
# print("are in the hash map.")
# # 9. get all keys in hash map
# print(hashmap.keys())
# # 10. clear the hash map
# hashmap.clear();
# print("The size of hash map is: " + str(len(hashmap)))


class Solution:
    def isIsomorphic(self, s: str, t: str) -> bool:
        hash1 = {}
        hash2 = {}

        for i in range(len(s)):
            hash1[s[i]] = hash1.get(s[i], "") + str(i)
            hash2[t[i]] = hash2.get(t[i], "") + str(i)
            if (hash1[s[i]] != hash2[t[i]]):
                return False
        return True
        




class Solution2:
    # O(N^2) at each pos iterate until find the next higher avg
    # O(n) use a dec monotinic stack where we push when the element is smaller and pop when its bigger
    # todo should  do optimized at some point
    def dailyTemperatures(self, temperatures: list[int]) -> list[int]:
        result = [0]*len(temperatures)
        stack = [] # init with first val
        for i, val in enumerate(temperatures):
            while(len(stack) != 0 and  val > temperatures[stack[-1]]): # pop when val is bigger then top of stack
                result[stack[-1]] = i - stack[-1] # store distance from bigger number
                stack.pop()

            stack.append(i)   
            
            
        return result
    # keep a stack of integerts when we encounter an expression take the top 2 and push on stack
    def evalRPN(self, tokens: list[str]) -> int:
        stack = []
        for i in tokens:
            if i in ['+', '-', '*', '/']:
                top = int(stack.pop())
                next_top = int(stack.pop())
                if i == '+':
                    stack.append(next_top+top)
                elif i == '-':
                    stack.append(next_top-top)
                elif i == '*':
                    stack.append(next_top*top)
                elif i == '/':
                    stack.append(next_top/top)
            else:
                stack.append(i)
        return int(stack[-1])

s = Solution2()
tokens = ["2", "1", "+", "3", "*"]


print(s.evalRPN(tokens))