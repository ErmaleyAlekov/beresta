#include "xsd/internal/schema_grammar.hpp"

#include "core/element.hpp"
#include "utils/xml_tokens.hpp"
#include <map>

namespace beresta::xsd::detail
{
    namespace
    {
        using View = std::string_view;

        // Позиции разделены пробелами, альтернативы — '|'. Суффикс ! требует атрибут.
        // Spaces separate slots, '|' separates choices. A trailing ! requires an attribute.
        const std::map<View, SchemaRule> RULES = {
            {"schema", {"include|import|redefine|override|annotation* defaultOpenContent? "
                        "annotation|simpleType|complexType|group|attributeGroup|element|attribute|notation*",
                        "targetNamespace version finalDefault blockDefault attributeFormDefault elementFormDefault "
                        "defaultAttributes xpathDefaultNamespace xml:lang"}},
            {"annotation", {"appinfo|documentation*", ""}},
            {"appinfo", {"", "source"}},
            {"documentation", {"", "source xml:lang"}},
            {"include", {"annotation?", "schemaLocation!"}},
            {"import", {"annotation?", "namespace schemaLocation"}},
            {"redefine", {"annotation|simpleType|complexType|group|attributeGroup*", "schemaLocation!"}},
            {"override", {"annotation? simpleType|complexType|group|attributeGroup|element|attribute|notation*", "schemaLocation!"}},
            {"notation", {"annotation?", "name! public system"}},
            {"element", {"annotation? simpleType|complexType? alternative* unique|key|keyref*",
                         "name! type substitutionGroup default fixed nillable abstract final block"}},
            {"localElement", {"annotation? simpleType|complexType? alternative* unique|key|keyref*",
                              "name! type default fixed nillable block form targetNamespace minOccurs maxOccurs"}},
            {"elementRef", {"annotation?", "ref! minOccurs maxOccurs"}},
            {"alternative", {"annotation? simpleType|complexType?", "test type xpathDefaultNamespace"}},
            {"attribute", {"annotation? simpleType?", "name! type default fixed inheritable"}},
            {"localAttribute", {"annotation? simpleType?", "name! type use default fixed form targetNamespace inheritable"}},
            {"attributeRef", {"annotation?", "ref! use default fixed inheritable"}},
            {"attributeGroup", {"annotation? attribute|attributeGroup* anyAttribute?", "name!"}},
            {"attributeGroupRef", {"annotation?", "ref!"}},
            {"group", {"annotation? all|choice|sequence", "name!"}},
            {"groupRef", {"annotation?", "ref! minOccurs maxOccurs"}},
            {"all", {"annotation? element|any|group*", "minOccurs maxOccurs"}},
            {"particle", {"annotation? element|group|choice|sequence|any*", "minOccurs maxOccurs"}},
            {"any", {"annotation?", "minOccurs maxOccurs namespace notNamespace notQName processContents"}},
            {"anyAttribute", {"annotation?", "namespace notNamespace notQName processContents"}},
            {"openAny", {"annotation?", "namespace notNamespace processContents"}},
            {"openContent", {"annotation? any?", "mode"}},
            {"defaultOpenContent", {"annotation? any", "mode appliesToEmpty"}},
            {"complexType", {"annotation? openContent? group|all|choice|sequence? attribute|attributeGroup* anyAttribute? assert*",
                             "name! mixed abstract final block defaultAttributesApply"}},
            {"localComplex", {"annotation? openContent? group|all|choice|sequence? attribute|attributeGroup* anyAttribute? assert*",
                              "mixed defaultAttributesApply"}},
            {"simpleContent", {"annotation? restriction|extension", ""}},
            {"complexContent", {"annotation? restriction|extension", "mixed"}},
            {"complexDerivation", {"annotation? openContent? group|all|choice|sequence? attribute|attributeGroup* anyAttribute? assert*",
                                   "base!"}},
            {"simpleExtension", {"annotation? attribute|attributeGroup* anyAttribute? assert*", "base!"}},
            {"simpleRestriction", {"annotation? simpleType? #facet* attribute|attributeGroup* anyAttribute? assert*", "base!"}},
            {"simpleType", {"annotation? restriction|list|union", "name! final"}},
            {"localSimple", {"annotation? restriction|list|union", ""}},
            {"restriction", {"annotation? simpleType? #facet*", "base"}},
            {"list", {"annotation? simpleType?", "itemType"}},
            {"union", {"annotation? simpleType*", "memberTypes"}},
            {"assert", {"annotation?", "test! xpathDefaultNamespace"}},
            {"assertion", {"annotation?", "test! xpathDefaultNamespace"}},
            {"facet", {"annotation?", "value! fixed"}},
            {"pattern", {"annotation?", "value!"}},
            {"enumeration", {"annotation?", "value!"}},
            {"unique", {"annotation? selector field field*", "name!"}},
            {"key", {"annotation? selector field field*", "name!"}},
            {"keyref", {"annotation? selector field field*", "name! refer!"}},
            {"identityRef", {"annotation?", "ref!"}},
            {"selector", {"annotation?", "xpath! xpathDefaultNamespace"}},
            {"field", {"annotation?", "xpath! xpathDefaultNamespace"}}
        };

        // Имя правила зависит от позиции объявления. / Select the declaration rule by context.
        View declarationRule(const Element& node, View parent)
        {
            View name = node.getLocalName();
            bool global = parent == "schema" || parent == "override" || parent == "redefine";
            if (!global && name == "simpleType") return "localSimple";
            if (!global && name == "complexType") return "localComplex";
            if (!global && name == "group") return "groupRef";
            if (!global && name == "attributeGroup") return "attributeGroupRef";
            if (!global && name == "element") return node.hasAttribute("ref") ? "elementRef" : "localElement";
            if (!global && name == "attribute") return node.hasAttribute("ref") ? "attributeRef" : "localAttribute";
            if ((name == "key" || name == "unique" || name == "keyref") && node.hasAttribute("ref")) return "identityRef";
            return name;
        }

    } // namespace

    // Фасеты XSD 1.1. / XSD 1.1 facets.
    bool isSchemaFacet(View name)
    {
        static constexpr View names[] = {"length", "minLength", "maxLength", "pattern", "enumeration",
            "whiteSpace", "maxInclusive", "maxExclusive", "minExclusive", "minInclusive",
            "totalDigits", "fractionDigits", "assertion", "explicitTimezone"};
        for (auto facet : names) if (name == facet) return true;
        return false;
    }

    // Встроенный тип и ссылка на тип взаимоисключающие.
    // Inline type definitions and type references are mutually exclusive.
    View typeChildren(const Element& node, View key, View children)

    {
        if (key == "restriction")
            return node.hasAttribute("base") ? "annotation? #facet*" : "annotation? simpleType #facet*";
        if (key == "list")
            return node.hasAttribute("itemType") ? "annotation?" : "annotation? simpleType";
        if (key == "union" && !node.hasAttribute("memberTypes"))
            return "annotation? simpleType simpleType*";
        if (key == "alternative")
            return node.hasAttribute("type") ? "annotation?" : "annotation? simpleType|complexType";
        if ((key == "attribute" || key == "localAttribute") && node.hasAttribute("type"))
            return "annotation?";
        if ((key == "element" || key == "localElement") && node.hasAttribute("type"))
            return "annotation? alternative* unique|key|keyref*";
        if (key == "openContent")
        {
            auto mode = node.getAttribute("mode").value_or("");
            auto tokens = utils::splitTokens(mode);
            return tokens.size() == 1 && tokens.front() == "none" ? "annotation?" : "annotation? any";
        }
        return children;
    }

    // Правила для локальных и глобальных компонентов. / Rules for local and global components.
    SchemaRule schemaRule(const Element& node, View parent)
    {
        View key = declarationRule(node, parent);
        if (key == "sequence" || key == "choice") key = "particle";
        if (key == "any" && (parent == "openContent" || parent == "defaultOpenContent")) key = "openAny";
        if (key == "restriction" || key == "extension")
        {
            if (parent == "complexContent") key = "complexDerivation";
            if (parent == "simpleContent") key = key == "extension" ? "simpleExtension" : "simpleRestriction";
        }
        if (isSchemaFacet(key) && !RULES.count(key)) key = "facet";
        SchemaRule rule = RULES.at(key);
        rule.children = typeChildren(node, key, rule.children);
        if (parent == "group" && (key == "particle" || key == "all")) rule.attributes = "";
        return rule;
    }

}
