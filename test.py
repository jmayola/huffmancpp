import sys
from heapq import heapify,heappop,heappush

# utils
def isLeaf(root):
    return root.left is None and root.right is None

class Node:
    """
    creates a node in order to be used in a binary tree
    """

    #initial state 
    def __init__(self,ch,freq,left=None,right=None):
        self.ch, self.freq = ch,freq
        self.left,self.right = left,right
    # less than
    def __lt__ (self,other):
        return self.freq < other.freq
# end of utils 

def getHuffmantree(text):
    if len(text) == 0:
        return
    freq={ch: text.count(ch) for ch in set(text)}
    # priority queue
    pq = [Node(k,v) for k,v in freq.items()]
    heapify(pq) # keeps track of the minimal element 

    while len(pq) > 1:
        left,right = heappop(pq),heappop(pq)
        newFreq = left.freq + right.freq
        heappush(pq,Node(None,newFreq,left,right))
    root = pq[0]
    return root

# Helper function to print the tree
def print_tree(node, prefix="", is_left=True):
    if node is None:
        return
    print(prefix + ("|- " if is_left else "--> ") + f"'{node.ch}': {node.freq}")
    if node.left or node.right:
        print_tree(node.left, prefix + ("│   " if is_left else "    "), True)
        print_tree(node.right, prefix + ("│   " if is_left else "    "), False)

# Traverse the Huffman Tree and store Huffman Codes in a dictionary
def encode(root, s, huffman_code):
    if root is None:
        return
    # found a leaf node
    if isLeaf(root):
        huffman_code[root.ch] = s if len(s) > 0 else '1'
 
    encode(root.left, s + '0', huffman_code)
    encode(root.right, s + '1', huffman_code)
 
 
# Traverse the Huffman Tree and decode the encoded string
def decode(root, index, s):
 
    if root is None:
        return index
 
    # found a leaf node
    if isLeaf(root):
        print(root.ch, end='')
        return index
 
    index = index + 1
    root = root.left if s[index] == '0' else root.right
    return decode(root, index, s)

if __name__ == '__main__':
    text = sys.argv[1] 
    root = getHuffmantree(text)
    huffmanCode = {}
    if root:
        print("Huffman Tree Structure:")
        print_tree(root)
        encode(root,'',huffmanCode)
        print(huffmanCode)
        print(text)
        s = ''
        for c in text:
            s += huffmanCode.get(c)
        print("encoded string: ",s)
        if isLeaf(root):
            # Special case: For input like a, aa, aaa, etc.
            while root.freq > 0:
                print(root.ch, end='')
                root.freq = root.freq - 1
        else:
            # traverse the Huffman Tree again and this time,
            # decode the encoded string
            index = -1
            while index < len(s) - 1:
                index = decode(root, index, s)
    else:
        print("Empty input or tree creation failed")