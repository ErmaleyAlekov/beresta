#include "xsd/internal/schema_grammar.hpp"
#include "xsd/internal/datatype_checks.hpp"
#include "core/element.hpp"
#include "utils/qualified_name.hpp"
#include "utils/xml_chars.hpp"
#include "utils/xml_tokens.hpp"

namespace beresta::xsd::detail
{
    namespace
    {
        using View = std::string_view;

        // Числовая лексика без ограничения машинной разрядностью.
        // Check numeric lexical space independently of machine integer width.
        bool natural(View value, bool positive)
        {
            bool negative = !value.empty() && value.front() == '-';
            if (negative || (!value.empty() && value.front() == '+')) value.remove_prefix(1);
            if (value.empty() || value.find_first_not_of("0123456789") != View::npos) return false;
            return value.find_first_not_of('0') == View::npos ? !positive : !negative;
        }

        // Тип значения фасета. / Lexical space of a facet value.
        bool facetValue(View kind, View value)
        {
            if (kind == "whiteSpace") return value == "collapse" || value == "replace" || value == "preserve";
            if (kind == "explicitTimezone") return value == "optional" || value == "required" || value == "prohibited";
            if (kind == "totalDigits") return natural(value, true);
            if (kind == "fractionDigits" || kind == "length" || kind == "minLength" || kind == "maxLength")
                return natural(value, false);
            return true;
        }

        // Лексика ссылок и связь префикса. / Check QName syntax and prefix binding.
        bool boundName(const Element& node, View value)
        {
            if (!utils::isValidQualifiedName(value)) return false;
            auto colon = value.find(':');
            return colon == View::npos || node.lookupNamespaceURI(std::string(value.substr(0, colon))).has_value();
        }

        // Списки способов вывода и ограничений. / Derivation and blocking lists.
        bool derivations(View kind, View name, View value)
        {
            if (value == "#all") return true;
            for (auto token : utils::splitTokens(value))
            {
                if (token == "restriction") continue;
                if (token == "extension" && kind != "simpleType") continue;
                if ((token == "list" || token == "union") && (name == "finalDefault" || kind == "simpleType")) continue;
                if (token == "substitution" && (name == "blockDefault" || (kind == "element" && name == "block"))) continue;
                return false;
            }
            return true;
        }

    } // namespace

    // Значения атрибутов документа схемы. / Schema document attribute values.
    bool validSchemaAttribute(const Element& node, View name, View value)
    {
        auto kind = node.getLocalName();
        if (name == "xpath") return validIdentityPath(node, value);
        if (name == "name") return utils::isValidName(value) && value.find(':') == View::npos;
        if (name == "xml:lang") return value.empty() || isLanguageLexical(value);
        if (name == "value") return facetValue(kind, value);
        if (name == "form" || name == "elementFormDefault" || name == "attributeFormDefault")
            return value == "qualified" || value == "unqualified";
        if (name == "use") return value == "optional" || value == "required" || value == "prohibited";
        if (name == "processContents") return value == "strict" || value == "lax" || value == "skip";
        if (name == "mode") return value == "suffix" || value == "interleave" || (kind == "openContent" && value == "none");
        if (name == "minOccurs" || name == "maxOccurs") return natural(value, false) || (name == "maxOccurs" && value == "unbounded");
        if (name == "block" || name == "final" || name == "blockDefault" || name == "finalDefault")
            return derivations(kind, name, value);
        if (name == "abstract" || name == "mixed" || name == "nillable" || name == "inheritable" ||
            name == "defaultAttributesApply" || name == "appliesToEmpty" || (name == "fixed" && isSchemaFacet(kind)))
            return isBooleanLexical(value);
        if (name == "type" || name == "base" || name == "ref" || name == "refer" || name == "itemType" || name == "defaultAttributes")
            return boundName(node, value);
        if (name == "memberTypes" || name == "substitutionGroup" || name == "notQName")
        {
            if (name == "substitutionGroup" && value.empty()) return false;
            for (auto token : utils::splitTokens(value))
            {
                if (name == "notQName" && (token == "##defined" || (kind == "any" && token == "##definedSibling"))) continue;
                if (!boundName(node, token)) return false;
            }
        }
        return true;
    }

}
