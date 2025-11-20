// main.cpp (lê arquivo *.properties e ecoa)

#include <Poco/AutoPtr.h>
#include <Poco/Util/PropertyFileConfiguration.h>
#include <iostream>

using Poco::AutoPtr;
using Poco::Util::PropertyFileConfiguration;

int main(int argc, char* argv[])
{
    if(argc < 2)
    {
        std::cout << "Uso: " << argv[0]
                  << " <arquivo.properties>\n";
        return 0;
    }

    try
    {
        AutoPtr<PropertyFileConfiguration> cfg =
            new PropertyFileConfiguration(argv[1]);

        std::cout << "Conteúdo de " << argv[1] << ":\n";
        std::vector<std::string> keys;
        cfg->keys(keys);
        for(const auto& k : keys)
            // std::cout << k << " = " << cfg->getRawString(k) <<
            // '\n';
            std::cout << k << " = " << cfg->getString(k) << '\n';
    }
    catch(const std::exception& ex)
    {
        std::cerr << "Erro: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
