#include <iostream>
#include <string>
#include <filesystem>
#include <opencv2/opencv.hpp>
/*
#include "nodes.h"
#include "load.h"
*/
using namespace cv;
using namespace std;
namespace fs = std::filesystem;

class ImageNode{
public:
    string image;
    ImageNode *prev, *next;

    ImageNode(string p){
        image = p;
        prev = next = NULL;
    }
};


class ImageList{
public:
    ImageNode *head, *tail, *current;
    ImageList(){
        head = tail = current = NULL;
    }
    void addimage(string image){
        ImageNode *new_node = new ImageNode(image);
        if(head == NULL){
            head = tail = current = new_node;
        } else {
            tail->next = new_node;
            new_node->prev = tail;
            tail = new_node;
        }
    }
    string current_path(){
        return current ? current->image : "";
    }
    void go_next(){
        if(current && current->next){
            current = current->next;
        }
    }
    void go_prev(){
        if(current && current->prev){
            current = current->prev;
        }
    }
};

vector<string> loadimages(string& folder){
    vector<string> paths;
    for(const auto& entry : fs::directory_iterator(folder)){
        string ext = entry.path().extension().string();
        if(ext == ".png" || ext == ".jpg" || ext == ".webp" || ext == ".jpeg"){
            paths.push_back(entry.path().string());
        }
    }
    return paths;
}

int main(void){
    string folder = "./images";
    vector<string> images = loadimages(folder);
    if(images.empty()){
        cout << "No images found.\n";
        return 0;
    }
    ImageList list;
    for(auto &img_path : images){
        list.addimage(img_path);
    }
    while(true){
        string path = list.current_path();
        Mat img = imread(path);
        if(img.empty()){
            cout << "failed to load" << path << endl;
            break;
        }
        imshow("Shrek Viewer", img);
        char key = waitKey(0);
        if(key == 'n'){list.go_next();}
        else if (key == 'p'){list.go_prev();}
        else if (key == 'q'){break;}
    }
    destroyAllWindows();
    return 0;
}
