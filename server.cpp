// #include <vector>
// #include <string>
// #include <boost/filesystem.hpp>
#include "log.hpp"
// #include "searcher.hpp"
// #include "cpp-httplib/httplib.h"

// int main()
// {
//     httplib::Server server;
//     server.Get("/hi", [](const httplib::Request &, httplib::Response &res) {
//         res.set_content("欢迎来到boost库", "text/plain: charset=utf-8");
//     });

//     server.listen("0.0.0.0", 8081);
//     std::string query,respon;
//     Searcher searcher;
//     while(true)
//     {
//         std::cout<<"输入搜索...  : ";
//         std::getline(std::cin,query);
//         searcher.search(query,&respon); 
//         std::cout<<respon<<std::endl;
//     }
//     return 0;
// }
#include "cpp-httplib/httplib.h"
#include "searcher.hpp"

const std::string root_path = "./wwwroot";

int main()
{
    Searcher searcher;

    httplib::Server svr;
    svr.set_base_dir(root_path.c_str());
    svr.Get("/s", [&searcher](const httplib::Request &req, httplib::Response &rsp){
            if(!req.has_param("word")){
                rsp.set_content("必须要有搜索关键字!", "text/plain; charset=utf-8");
                return;
            }
            std::string word = req.get_param_value("word");
            LOG(logLevel::INFO)<<"用户在搜索"<<word;
            std::string json_string;
            searcher.search(word, &json_string);
            rsp.set_content(json_string, "application/json");
    });

    svr.listen("0.0.0.0", 8081);
    return 0;
}

