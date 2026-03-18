#include <iostream>
#include <string>
#include <vector>
#include <stack>

struct Node
{
    std::string content;
    std::string type;
    std::vector<Node*>  children;
};

static void printTree(Node* node, int depth = 0) {
    std::string identation;
    for(int i = 0 ; i < depth; i++)
        identation += " ";
    std::cout << identation;
    std::cout << "Node : "<<node->type;
    std::cout << " - Content : "<<node->content;
    std::cout << std::endl;
    if(node->children.empty()) return;
    for(Node* child : node->children) {
        printTree(child,depth+3);
    }
}

static std::string getNextToken(const std::string& html, int& pos) {
    if(pos >= html.size() - 1) return "";
    std::string element;
    for(int i = 0; i+pos < html.size() ; i++)
    {
        if(element.empty())
        {
            element += html[i+pos];
        }
        else {
            if(html[i+pos] == '<') {
                pos += element.size();
                return element;
            }
            else if(html[i+pos] == '>')
            {
                element += html[i+pos];
                pos += element.size();
                return element;
            }
            else {
                element += html[i+pos];
            }
        }
    }
    if(!element.empty())
        return element;
    return "";
}

static std::string extractTagName(const std::string& token) {
    if(token[0] == '<' && token[token.size() - 1] == '>') {
        return token.substr(1,token.size()- 2);
    }
    return token;
}

/*
token <div> → crée un nœud div, empile le
token <p> → crée un nœud p, l'ajoute comme enfant du sommet de la pile, puis empile le
token Hello → crée un nœud texte, l'ajoute comme enfant du sommet de la pile
token </p> → dépile le sommet (le p est terminé)
token </div> → dépile le sommet (le div est terminé)
*/
static Node* parse(const std::string& html) {
    std::string element;
    int pos = 0;
    Node *top_node;
    std::stack<Node *> node_stack;
    do {
        element = getNextToken(html,pos);
        if(element.empty()) break;
        if(element[0] == '<' && element[1] == '/') {
            node_stack.pop();
        }
        else if(element[0] == '<')
        {
            Node *node = new Node();
            node->type = extractTagName(element);
            if(!node_stack.empty()) {
                node_stack.top()->children.push_back(node);
            } 
            else {
                top_node = node;
            }
            node_stack.push(node);
        }else {
            Node *node = new Node();
            node->type = "text";
            node->content = element;
            if(!node_stack.empty()) {
                node_stack.top()->children.push_back(node);
            }
            else {
                top_node = node;
            }
        }
    } while (!element.empty());
    return top_node;
}

int main() {
    std::string html = "<html>"
    "<head><title>Test</title>"
    "</head><body><div><h1>Bonjour</h1>"
    "<p>Voici un <span>texte</span> important</p>"
    "</div><ul><li>Item 1</li><li>Item 2</li><li>Item 3</li></ul></body>"
    "</html>";
    Node *node = parse(html);
    printTree(node);
    std::cout << std::endl;
    return 0;
}