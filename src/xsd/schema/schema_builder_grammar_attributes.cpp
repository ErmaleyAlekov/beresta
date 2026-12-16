#include "xsd/internal/schema_builder.hpp"
#include "xsd/internal/schema_grammar.hpp"
#include "i18n/i18n.hpp"
#include "utils/xml_tokens.hpp"

namespace beresta::xsd::detail
{
    namespace
    {
        using View = std::string_view;

        // Имена с префиксом языка схем не являются расширениями.
        // Names qualified with the schema namespace are not extension attributes.
        bool extensionAttribute(const Element& element, View name)
        {
            auto colon = name.find(':');
            if (name == "xmlns" || name.substr(0, colon) == "xmlns") return true;
            if (colon == View::npos || name == "xml:lang") return false;
            auto uri = element.lookupNamespaceURI(std::string(name.substr(0, colon)));
            return uri && !uri->empty() && *uri != XSD_NAMESPACE_URI;
        }

        // Проверка списка разрешённых имён. / Match permitted attribute names.
        bool allowedAttribute(const Element& element, View name, const std::vector<View>& names)
        {
            auto kind = element.getLocalName();
            if (name == "xml:lang") return true;
            if (name == "id" && kind != "appinfo" && kind != "documentation") return true;
            for (auto token : names)
            {
                if (token.back() == '!') token.remove_suffix(1);
                if (name == token) return true;
            }
            return false;
        }

    } // namespace

    // Ограничения, зависящие от соседних атрибутов. / Cross-attribute constraints.
    static bool compatibleAttribute(const Element& node, View name, View value)

    {
        if (name == "notNamespace" && (value.empty() || node.hasAttribute("namespace"))) return false;
        if (name == "form" && node.hasAttribute("targetNamespace")) return false;
        if (name == "default" && node.hasAttribute("fixed")) return false;
        return true;
    }

    // Проверка присутствия и лексики до чтения значений по умолчанию.
    // Check presence and lexical space before applying defaults.
    void SchemaBuilder::checkGrammarAttributes(const Element& element, View attributes) const
    {
        auto names = utils::splitTokens(attributes);
        for (auto name : names)
        {
            if (name.back() != '!') continue;
            name.remove_suffix(1);
            if (!element.hasAttribute(std::string(name)))
                fail(element, i18n::format(i18n::Message::SCHEMA_REQUIRED_ATTRIBUTE, {std::string(name)}));
        }
        for (const auto& attribute : element.getAttributes())
        {
            const auto& name = attribute.name;
            if (extensionAttribute(element, name)) continue;
            if (!allowedAttribute(element, name, names))
                fail(element, i18n::format(i18n::Message::SCHEMA_INVALID_ATTRIBUTE, {name, std::string(element.getLocalName())}));
            auto value = normalizeWhiteSpace(attribute.value, WhiteSpace::COLLAPSE);
            if (!compatibleAttribute(element, name, value) || !validSchemaAttribute(element, name, value) ||
                (name == "xml:lang" && value.empty() && !attribute.value.empty()))
                fail(element, i18n::format(i18n::Message::SCHEMA_ATTRIBUTE_VALUE_INVALID, {name, attribute.value}));
        }
    }

}
