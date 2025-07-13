#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "log.hpp"
#include "Util.hpp"
#include "index.hpp"

const std::string Hpath = "asset/input";
const std::string purePath = "asset/pure/";
typedef struct Doc{
    std::string _title;
    std::string _body;
    std::string _url;
}Doc;

bool extractTitle(const std::string& content,std::string* title){
    std::string lableStart = "<title>",lableEnd = "</title>";
    int start = content.find(lableStart);
    int end = content.find(lableEnd);
    if(start==std::string::npos || end==std::string::npos){
        return false;
    }
    //<title>ovo</title>
    start += lableStart.size();
    if(start > end){
        return false;
    }
    *title = content.substr(start,end-start);
    return true;
}

void discardLable(const std::string& content,std::string* body){
    typedef enum Status{
        LABLE,
        CONTENT
    }Status;
    Status sta = LABLE;
    for(auto c:content){
        switch (sta)
        {
        case LABLE:
            if(c=='>'){
                sta = CONTENT;
            }
            break;
        case CONTENT:
            if(c=='<'){
                sta = LABLE;
                break;
            }
            if(c=='\n'){
                c=' ';
            }
            *body+=c;
        }
    }
}

void extractUrl(const std::string& filePath,std::string* url)
{
    static std::string official = "https://www.boost.org/doc/libs/latest/doc/html"; 
    *url = official+ filePath.substr(Hpath.size());
}

bool parseHtml(const std::vector<std::string>& files,std::vector<Doc>* docs)
{
    for(const auto& file:files){
        Doc doc;
        std::string content;
        Util::ReadFile(file,&content);
        if(!extractTitle(content,&doc._title)){
            continue;
        }
        discardLable(content,&doc._body);
        extractUrl(file,&doc._url);
        // docs->emplace_back(doc);
        //移动构造避免拷贝
        docs->push_back(std::move(doc));
    }

    return true;
}

bool WritePure(const std::vector<Doc> docs,const std::string& pureFile){
    std::string src;
#define SEP "\3"
#define DEL "\n"
    for(const auto& d:docs)
    {
        src += d._title + SEP + d._body + SEP + d._url + DEL;
    }
    return Util::WriteFile(src,pureFile);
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
    // std::string s = "hello,,,bybit,nice,!,  8";
    // std::vector<std::string> vec;
    // Util::Split(s,",",&vec);
    // for(auto& s:vec){
    //     std::cout<<s<<std::endl;
    // }
    std::string str ="你写得越具体，问得就越专业。写“数据处理”，就可能问你 pandas；写“爬虫”，就会问你 headers / 反爬机制";
    std::vector<std::string> v;
    // jieba->CutStringHelper(str,&v);
    JiebaUtil::CutString(str,&v);
    for(auto &e: v){
        std::cout<<e<<std::endl;
    }
    std::vector<int> vec = {1,2};
    vec.back() = 3;
    std::cout<<vec.back()<<std::endl;



    // std::vector<std::string> fileList;
    // if(!searchHtml(Hpath,&fileList)){
    //     return 1;
    // }
    // std::vector<Doc> docs;
    // parseHtml(fileList,&docs); 
    // if(!WritePure(docs,purePath+"pure.txt")){
    //     std::cout<<"WritePure fail"<<std::endl;
    // }
    // std::vector<Doc> docs;
    // Doc doc1;
    // doc1._body = "h";
    // doc1._url = "h";
    // doc1._title = "h";
    // docs.push_back(std::move(doc1));
    // std::cout<<doc1._body<<std::endl;
    // std::cout<<doc1._url<<std::endl;
    // std::cout<<doc1._title<<std::endl;
    return 0;
}
