pip install conan
echo "app.name=Demo" > config.properties
make rebuild
make run ARGS=config.properties


O erro acontece por causa da forma como a biblioteca **POCO** interpreta as chaves de configuração.

Para o POCO, o caractere ponto (`.`) é um separador de hierarquia (como uma barra `/` em caminhos de pastas).

### O Diagnóstico

No seu arquivo:
`app.name=Demo`

O POCO não vê uma chave chamada `"app.name"`. Ele vê:

1.  Um nó raiz chamado **`app`** (que atua como uma "pasta").
2.  Dentro de `app`, uma propriedade chamada **`name`**.

Quando você executa este código:

```cpp
cfg->keys(keys); // Retorna apenas "app" (o nível superior)
// ...
cfg->getRawString("app"); // Tenta ler o valor de "app"
```

Você está pedindo o valor de string de `app`. Mas `app` não tem valor, ele é apenas um "nó" que contém outras coisas (neste caso, `name`). Por isso o erro **"Not found"** (não há valor associado diretamente à chave "app").

-----

### Como corrigir

Existem duas formas de resolver isso, dependendo do seu objetivo:

#### Solução 1: Você quer acessar o valor específico

Se você sabe qual chave está procurando, use o caminho completo (full path):

```cpp
// Em vez de iterar cegamente, busque o caminho completo
if (cfg->hasProperty("app.name")) {
    std::cout << "app.name = " << cfg->getString("app.name") << std::endl;
}
```

#### Solução 2: Você quer listar (dump) todas as chaves recursivamente

Se o objetivo do seu programa é imprimir tudo o que há no arquivo, você precisa de uma função recursiva que "entra" nos nós (como `app`) para encontrar as folhas (como `name`).

Aqui está a versão corrigida do seu `main.cpp`:

```cpp
#include <Poco/AutoPtr.h>
#include <Poco/Util/PropertyFileConfiguration.h>
#include <Poco/Util/AbstractConfiguration.h>
#include <iostream>
#include <vector>

using Poco::AutoPtr;
using Poco::Util::PropertyFileConfiguration;
using Poco::Util::AbstractConfiguration;

// Função auxiliar recursiva para imprimir chaves aninhadas
void printConfiguration(AbstractConfiguration& cfg, const std::string& basePath = "")
{
    std::vector<std::string> keys;
    // Se for a raiz, pega chaves da raiz. Se for uma View, pega chaves locais.
    cfg.keys(keys); 

    for(const auto& k : keys)
    {
        // Constrói a chave completa (ex: "app.name")
        std::string fullKey = basePath.empty() ? k : basePath + "." + k;

        // Tenta pegar como string. Se falhar, provavelmente é um nó intermediário (pasta)
        try {
            // O POCO não tem um jeito direto de dizer "isso é nó ou folha", 
            // mas podemos checar se existe um valor string direto.
            // Se a chave tiver filhos, o getString pode falhar ou retornar vazio dependendo da versão,
            // mas aqui vamos tentar imprimir.
            
            // Dica: Para garantir que estamos pegando folhas, podemos verificar se é expansível,
            // mas a forma mais simples é tentar criar uma View.
            
            // Abordagem segura: Cria uma 'View' para ver se há filhos
            AutoPtr<AbstractConfiguration> view = cfg.createView(k);
            std::vector<std::string> childKeys;
            view->keys(childKeys);

            if (childKeys.empty()) {
                // É uma folha (tem valor)
                std::cout << fullKey << " = " << cfg.getString(k) << '\n';
            } else {
                // É um nó (tem filhos), recursão!
                printConfiguration(*view, fullKey);
            }
        }
        catch(...) {
            // Ignora erros de acesso e continua
        }
    }
}

int main(int argc, char* argv[])
{
    if(argc < 2)
    {
        std::cout << "Uso: " << argv[0] << " <arquivo.properties>\n";
        return 0;
    }

    try
    {
        AutoPtr<PropertyFileConfiguration> cfg = new PropertyFileConfiguration(argv[1]);
        std::cout << "Conteúdo de " << argv[1] << ":\n";
        
        // Chama a função recursiva passando o objeto de configuração
        printConfiguration(*cfg);
    }
    catch(const std::exception& ex)
    {
        std::cerr << "Erro Fatal: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
```

### Resumo das Mudanças

1.  **Remoção do loop simples:** O loop simples `keys()` só vê a "superfície".
2.  **Logica de "View":** O POCO usa o conceito de `createView(key)` para focar em uma sub-árvore (ex: focar apenas dentro de `app`).
3.  **Recursão:** Se detectamos que uma chave tem filhos (ou seja, `view->keys` não está vazio), mergulhamos nela. Se não tem filhos, imprimimos o valor.

Gostaria que eu explicasse mais sobre como funcionam as `Views` no POCO ou essa solução recursiva já atende ao seu teste?

