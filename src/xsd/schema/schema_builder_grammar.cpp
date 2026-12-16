#include "xsd/internal/schema_builder.hpp"
#include "xsd/internal/schema_grammar.hpp"
#include "core/character_node.hpp"
#include "i18n/i18n.hpp"
#include "utils/xml_chars.hpp"

namespace beresta::xsd::detail
{
    namespace
    {
        using View = std::string_view;

        // Один шаг модели содержимого. / Match one position in the content model.
        bool accepts(View choices, View child)
        {
            if (choices == "#facet") return isSchemaFacet(child);
            while (!choices.empty())
            {
                auto bar = choices.find('|');
                if (choices.substr(0, bar) == child) return true;
                if (bar == View::npos) break;
                choices.remove_prefix(bar + 1);
            }
            return false;
        }

        // Курсор движется только вперёд. / The cursor only moves forward.
        bool advanceSlot(View& slots, View child)
        {
            while (!slots.empty())
            {
                auto space = slots.find(' ');
                View slot = slots.substr(0, space);
                char suffix = slot.back();
                if (suffix == '?' || suffix == '*') slot.remove_suffix(1);
                bool matched = accepts(slot, child);
                if (matched && suffix == '*') return true;
                if (!matched && suffix != '?' && suffix != '*') return false;
                slots = space == View::npos ? View{} : slots.substr(space + 1);
                if (matched) return true;
            }
            return child.empty();
        }

        // Определение контекста вложенного компонента. / Identify the enclosing schema component.
        View parentKind(const Element& node)
        {
            auto parent = node.getParent();
            if (!parent || parent->getType() != NodeType::ELEMENT) return {};
            return static_cast<const Element*>(parent)->getLocalName();
        }

    } // namespace

    // Проверка документа до раскрытия групп и наследования. / Check before expansion and inheritance.
    void SchemaBuilder::checkSchemaGrammar(const Element& element) const
    {
        auto name = element.getLocalName();
        auto rule = schemaRule(element, parentKind(element));
        checkGrammarAttributes(element, rule.attributes);
        if (name == "appinfo" || name == "documentation") return;
        View slots = rule.children;
        bool first = true;
        for (auto node = element.getFirstChild(); node; node = node->getNextSibling())
        {
            if (node->getType() == NodeType::TEXT || node->getType() == NodeType::CDATA_SECTION)
            {
                if (!utils::isWhitespaceOnly(static_cast<const CharacterNode*>(node)->getValue()))
                    fail(element, i18n::format(i18n::Message::SCHEMA_CHILD_NOT_ALLOWED, {"#text", std::string(name)}));
            }
            if (node->getType() != NodeType::ELEMENT) continue;
            const auto& child = static_cast<const Element&>(*node);
            if (!versionAccepted(child)) continue;
            auto kind = child.getLocalName();
            if (name == "complexType" && first && (kind == "simpleContent" || kind == "complexContent"))
                slots = "simpleContent|complexContent";
            if (child.getNamespaceURI().value_or("") != XSD_NAMESPACE_URI || !advanceSlot(slots, kind))
                fail(child, i18n::format(i18n::Message::SCHEMA_CHILD_NOT_ALLOWED, {std::string(kind), std::string(name)}));
            if (kind != "annotation") first = false;
        }
        if (!advanceSlot(slots, {}))
            fail(element, i18n::format(i18n::Message::SCHEMA_CONTENT_INCOMPLETE, {std::string(name), std::string(slots)}));
    }

}
