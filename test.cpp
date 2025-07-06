#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "log.hpp"
#include "Util.hpp"
const std::string Hpath = "./asset/input";

struct Doc{
    std::string _title;
    std::string _body;
    std::string _url;
};
bool extractTitle(const std::string& content,std::string* title){
    std::string lableStart = "<title>",lableEnd = "</title>";
    int start = content.find(lableStart);
    int end = content.find(lableEnd);
    if(start==std::string::npos || end==std::string::npos){
        return false;
    }
    //<title>ovo</title>
    *title = content.substr(start+lableStart.size(),end-start-lableStart.size());
    return true;
}
void extractBody(const std::string& file);
void extractUrl();
bool parseHtml(const std::vector<std::string>& files,std::vector<Doc>* docs)
{
    for(const auto& file:files){
        std::string content;
        Util::ReadFile(file,&content);
        std::string title;
        if(extractTitle(content,&title)){
            std::cout<<title<<std::endl;
        }
    }

    return true;
}
bool searchHtml(const std::string& src,std::vector<std::string>* fileList)
{
    namespace fs = boost::filesystem;
    fs::path dir(src);
    if(!fs::exists(dir) || !fs::is_directory(dir)){
        LOG(logLevel::ERROR)<< "File error";
        return false;
    }

    for (const auto& entry : fs::recursive_directory_iterator(dir)) {
        if (fs::is_regular_file(entry)) {
            const fs::path& file_path = entry.path();
            if (file_path.extension() == ".html") {
                fileList->push_back(file_path.string());
            }
        }
    }
    return true;

}

int main()
{
    std::vector<std::string> fileList;
    if(!searchHtml(Hpath,&fileList)){
        return 1;
    }
    std::vector<Doc> docs;
    parseHtml(fileList,&docs);
    return 0;
}
