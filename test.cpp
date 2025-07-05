#include <vector>
#include <string>
#include <filesystem>
#include <boost/filesystem.hpp>
#include "log.hpp"
const std::string Hpath = "./asset/input";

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
    if(searchHtml(Hpath,&fileList)){
        for(const auto& s:fileList){
            std::cout<<s<<std::endl;
        }
    }
    std::cout<<fileList.size()<<std::endl;
    return 0;
}