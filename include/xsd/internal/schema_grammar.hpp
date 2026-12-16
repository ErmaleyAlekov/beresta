#pragma once

#include <string_view>

namespace beresta { class Element; }

namespace beresta::xsd::detail
{
    // Модель содержимого и атрибуты. / Content model and attributes.
    struct SchemaRule
    {
        std::string_view children;
        std::string_view attributes;
    };

    SchemaRule schemaRule(const Element& node, std::string_view parent);
    bool isSchemaFacet(std::string_view name);
    bool validIdentityPath(const Element& part, std::string_view path);
    bool validSchemaAttribute(const Element& node, std::string_view name, std::string_view value);
}
