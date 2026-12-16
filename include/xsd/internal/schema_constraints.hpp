#pragma once

#include "xsd/schema.hpp"

namespace beresta::xsd::detail
{
    // Условия корректности компонентов. / Schema component constraints.
    bool validListItem(const SimpleType& item);
    bool restrictsAttributes(const ComplexType& type, const ComplexType& base, bool inherits = true);
    bool restrictsContent(const ComplexType& type, const ComplexType& base);
    bool deterministicModel(const ComplexType& type);
    std::vector<const ElementDecl*> activeElements(const ComplexType& type);
    bool consistentElements(const ComplexType& type);
    bool coveredNames(const ComplexType& type, const ComplexType& base);
    bool validSimpleBase(TypeRef base, bool extension, bool nested);
    bool validExtension(const ComplexType& type, const ComplexType& base);
}
