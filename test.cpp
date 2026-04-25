#include<iostream>
#include<vector>
#include<fstream>
struct alphaTree
{
    char value;
    bool is_final=false;
    std::vector<alphaTree*> nodes;
};

void inputString(std::string String,std::vector<alphaTree*> &nodes);
bool verifyString(std::string String,std::vector<alphaTree*> &nodes, bool is_word=false);

int main(){
 alphaTree first_node;
 first_node.value='o';
for (char c='a' ;c<='z';c++){
    first_node.nodes.push_back(new alphaTree{c});
}

std::ifstream file("word.txt");
if(!file.is_open()){
    std::cout<<"no word"<<std::endl;
}

std::string line;
while(std::getline(file,line)){
    if(line.empty()){
        continue;
    }
    inputString(line,first_node.nodes);
    std::cout<<"inserted " + line<<std::endl;
}
bool continu=true;
std::string userInput="o";
while (continu){
    std::cout<<"give me a number and i will tell you if it's real or not"<<std::endl;
    std::cin>>userInput;
    (verifyString(userInput,first_node.nodes))? std::cout<<"it's real"<<std::endl : std::cout<<"it's not real"<<std::endl;
    
}
 return 0;
}

void inputString(std::string String, std::vector<alphaTree*> &currentNode)
{
    bool isLastChar=false;

    if (String.empty()){
        return;
    }
    if (String.size()==1){
        isLastChar=true;
    }

    alphaTree* targetNode =nullptr;
    char tar = String[0];
    String.erase(String.begin());


    for(int i=0;i<currentNode.size();i++){
        if(currentNode[i]->value==tar){
            if(isLastChar){
              targetNode=currentNode[i];
              targetNode->is_final=true;
              break;
            }
            else{
              targetNode=currentNode[i];
              break;

            }
        }
    }

    if(targetNode==nullptr){
        if(isLastChar){
        targetNode=new alphaTree{tar,true};
        currentNode.push_back(targetNode);
        }
        else{
        targetNode=new alphaTree{tar};
        currentNode.push_back(targetNode);
        }
       
    }

    inputString(String,targetNode->nodes);
    
}

bool verifyString(std::string String, std::vector<alphaTree *> &nodes,bool is_word)
{
    if (String.empty()){
        return false;
    }
    char targChar=String[0];
    String.erase(String.begin());
    alphaTree* nextNode =nullptr;

    for(int i=0;i<nodes.size();i++){
        if(nodes[i]->value==targChar){
                if (String.empty()){
                    return nodes[i]->is_final;
                }

                return verifyString(String,nodes[i]->nodes);
        }
        
    }


    return false;
}

