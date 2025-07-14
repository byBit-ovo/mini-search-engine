#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "log.hpp"
#include "searcher.hpp"


int main()
{
    std::string query,respon;
    Searcher searcher;
    while(true)
    {
        std::cout<<"输入搜索...  : ";
        std::getline(std::cin,query);
        searcher.search(query,&respon);
        std::cout<<respon<<std::endl;
        std::cout<<query<<std::endl;
    }
    return 0;
}
