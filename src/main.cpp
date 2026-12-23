#include "cangjie/CHIR/IR/CHIRBuilder.h"
#include "cangjie/CHIR/IR/Package.h"
#include "cangjie/CHIR/Serializer/CHIRDeserializer.h"

#include <iostream>

using namespace Cangjie::CHIR;

int main(int argc, char** argv)
{
    if (argc != 2) {
        std::cerr << "usage: cjr-translator file.chir\n";
        return 2;
    }
    std::unordered_map<unsigned int, std::string> fileNames;
    CHIRContext context(&fileNames);
    CHIRBuilder builder(context);
    ToCHIR::Phase phase;
    if (!CHIRDeserializer::Deserialize(argv[1], builder, phase)) {
        return 1;
    }
    for (auto func : context.GetCurPackage()->GetGlobalFuncsWithBody()) {
        std::cout << func->GetIdentifier() << "\n";
    }
    return 0;
}
