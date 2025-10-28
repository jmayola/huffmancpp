#include <iostream>
#include <string>
#include <queue>
#include <fstream>
#include <unordered_map>
using namespace std;
 
#define EMPTY_STRING ""
 
// el arbol de nodos
struct Node
{
    char ch;
    int freq;
    Node *left, *right;
};
 
// utilidad para crear un nuevo nodo.
Node* getNode(char ch, int freq, Node* left, Node* right)
{
    Node* node = new Node();
 
    node->ch = ch;
    node->freq = freq;
    node->left = left;
    node->right = right;
 
    return node;
}
 
// utilidad para comparar objetos para ser usados en los heap
struct comp
{
    bool operator()(const Node* l, const Node* r) const
    {
        // la prioridad mas alta tiene menos frecuencia
        return l->freq > r->freq;
    }
};
 
// utilidad para verificar si el arbol binario contiene un solo nodo
bool isLeaf(Node* root) {
    return root->left == nullptr && root->right == nullptr;
}
 
// recorre el arbol binario y codifica los caracteres para almacenarlos en un map
void encode(Node* root, string str, unordered_map<char, string> &huffmanCode)
{
    if (root == nullptr) {
        return;
    }
 
    // se encontro un nodo solitario
    if (isLeaf(root)) {
        huffmanCode[root->ch] = (str != EMPTY_STRING) ? str : "1";
    }
 
    encode(root->left, str + "0", huffmanCode);
    encode(root->right, str + "1", huffmanCode);
}
 
// recorre el arbol binario y decodifica el string
void decode(Node* root, int &index, string str)
{
    if (root == nullptr) {
        return;
    }
 
    // se encontro un nodo solitario
    if (isLeaf(root))
    {
        cout << root->ch;
        return;
    }
 
    index++;
 
    if (str[index] == '0') {
        decode(root->left, index, str);
    }
    else {
        decode(root->right, index, str);
    }
}
 
// contstruye un arbol binario, imprimiendo resultados
void buildHuffmanTree(string text)
{
    // caso base, retorna nada
    if (text == EMPTY_STRING) {
        return;
    }
 
    // cuenta la frecuencia de cada caracter y lo guarda en un map
    unordered_map<char, int> freq;
    for (char ch: text) {
        freq[ch]++;
    }
 
    // crea una lista de prioridades y los almacena en nodos del arbol binario
    priority_queue<Node*, vector<Node*>, comp> pq;
 
    // crea un nodo hoja por cada caracter y lo anhade
    // a la lista de prioridades
    for (auto pair: freq) {
        pq.push(getNode(pair.first, pair.second, nullptr, nullptr));
    }
 
    // ejecutar hasta que haya mas de uno en la lista
    while (pq.size() != 1)
    {
        // Remove the two nodes of the highest priority
        // sacamos dos de los nodos con mayor prioridad
        // (menor frecuencia) de la lista
 
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top();    pq.pop();
 
        // crea un nuevo nodo con otros dos nodos como hijos
        // con una frecuencia igual a la suma de los dos nodos anteriores
        // anhadiendo una nueva a la lista de prioridades
        // Add the new node to the priority queue.
 
        int sum = left->freq + right->freq;
        pq.push(getNode('\0', sum, left, right));
    }
 
    // almacena la ruta a la cima de el arbol binario
    Node* root = pq.top();
 
    // recorre el arbol binario y almacena los codigos
    // en un map y los imprime por consola
    unordered_map<char, string> huffmanCode;
    encode(root, EMPTY_STRING, huffmanCode);
 
    cout << "Huffman Codes are:\n" << endl;
    for (auto pair: huffmanCode) {
        cout << pair.first << " " << pair.second << endl;
    }
 
    cout << "\nThe original string is:\n" << text << endl;
 
    // imprimir mensaje codificado
    string str;
    for (char ch: text) {
        str += huffmanCode[ch];
    }
 
    cout << "\nThe encoded string is:\n" << str << endl;
    cout << "\nThe decoded string is:\n";
 
    if (isLeaf(root))
    {
        // caso especial en caso de que varios caracteres se repitran
        while (root->freq--) {
            cout << root->ch;
        }
    }
    else {
        // repasamos el arbol binario otra vez pero esta vez
        // decodificamos a tipo string
        int index = -1;
        while (index < (int)str.size() - 1) {
            decode(root, index, str);
        }
    }
}
 

int main(int argc, char* argv[])
{
    ifstream file(argv[1], ios::in);
    string text = "Huffman coding is a data compression algorithm.";
    string str((istreambuf_iterator<char>(file)), 
           istreambuf_iterator<char>());
    buildHuffmanTree(str);
    file.close();
 
    return 0;
}