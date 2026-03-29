#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

class foobar {
    public:
    std::string name;
    int position;

    foobar() {
        position = 0;
    }

    std::string getName() {
        return name;
    }

    virtual int getStrength() {
        return position;
    }
};

class foo : public foobar{
    int getStrength() override {
        return position*3;
    }
};

class bar : public foobar {
    int getStrength() override {
        return position+15;
    }
};

//foobar = position (1 indexed)
//foo = position (1 indexed) * 3
//bar = position (1 indexed) + 15

int main() {

    std::vector<foobar*> vec;

    std::string input_file;
    std::string output_file;

    std::cout << "Enter the name of the input file: ";

    std::cin >> input_file;

    std::ifstream ReadFile(input_file);

    if(!ReadFile.is_open()) {
        std::cerr << "Could not open file";
        return 1;
    }

    std::cout << "Enter the name of the output file: ";

    std::cin >> output_file;

    std::string line;

    while(std::getline(ReadFile, line)) {
        std::string classtoken, nametoken;
        std::stringstream tokens(line);

        tokens >> classtoken >> nametoken;

        if(classtoken == "foobar") {
            foobar* foobar_obj = new foobar();
            foobar_obj->name = nametoken;
            vec.push_back(foobar_obj);
        }

        else if(classtoken == "foo") {
            foo* foo_obj = new foo();
            foo_obj->name = nametoken;
            vec.push_back(foo_obj);
        }

        else if(classtoken == "bar") {
            bar* bar_obj = new bar();
            bar_obj->name = nametoken;
            vec.push_back(bar_obj);
        }

        else {
            continue;
        }
    }

    ReadFile.close();

    int pos = 1;

    for(int i = vec.size()-1; i >= 0; i--) {
        vec[i]->position = pos++;
    }

    std::ofstream WriteFile(output_file);

    if(!WriteFile.is_open()) {
        std::cerr << "Could not open file";
        return 1;
    }

    for(int i = 0; i < vec.size(); i++) {
        WriteFile << vec[i]->getName() << " " << vec[i]->getStrength() << std::endl;
    }

    for(int i = 0; i < vec.size(); i++) {
        delete vec[i];
    }

    WriteFile.close();

}

