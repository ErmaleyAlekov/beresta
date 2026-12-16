#include "xsd/internal/schema_builder.hpp"
#include "exception/dom_exception.hpp"
#include "i18n/i18n.hpp"
#include "utils/qualified_name.hpp"

#include <utility>

namespace beresta::xsd::detail
{
    /*
    ** Атрибуты типа: xs:attribute, ссылки xs:attributeGroup (раскрываются
    ** рекурсивно) и xs:anyAttribute. Возвращается «полный» локальный шаблон
    ** атрибутов (3.4.2): собственный xs:anyAttribute, пересечённый с шаблонами
    ** групп; без собственного — пересечение шаблонов групп; nullopt — шаблона нет.
    **
    ** The attributes of a type: xs:attribute, xs:attributeGroup references (expanded
    ** recursively) and xs:anyAttribute. The "complete" local attribute wildcard is
    ** returned (3.4.2): the own xs:anyAttribute intersected with the wildcards
    ** of the groups; without an own one — the intersection of the group wildcards; nullopt — no wildcard.
    */
    std::optional<AttributeWildcard> SchemaBuilder::buildAttributes(const Element& parent,
        const SchemaSource& source, ComplexType& owner, std::size_t depth, std::set<const Element*>* uses)
    {
        NestingGuard nesting(*this, parent);
        std::optional<AttributeWildcard> own;
        std::optional<AttributeWildcard> groups;
        std::set<const Element*> local;
        if (!uses) uses = &local;

        if (depth > 32)
            fail(parent, i18n::format(i18n::Message::SCHEMA_ATTRIBUTE_GROUPS_TOO_DEEP));
        for (const Element* child : schemaChildren(parent))
        {
            std::string_view kind = child->getLocalName();
            if (kind == "attribute" && uses->insert(child).second)
            {
                AttributeUse use = buildAttributeUse(*child, source, false);
                if (!use.prohibited || isSchemaElement(parent, "restriction"))
                {
                    if (_incomplete.count(&owner))
                        _attributeOrigins[&owner][{use.namespaceUri, use.name}] = child;
                    addAttribute(owner, std::move(use));
                }
            }
            else if (kind == "anyAttribute")
                own = readAttributeWildcard(*child, source);
            else if (kind == "attributeGroup")
                mergeGroupWildcard(groups, attributeGroupWildcard(*child, owner, depth, *uses), *child);
        }
        if (!own.has_value())
            return groups;
        mergeGroupWildcard(own, groups, parent);
        return own;
    }

    // Ссылка xs:attributeGroup ref="...": атрибуты группы — в owner, её шаблон — результат
    // An xs:attributeGroup ref="..." reference: the group's attributes go into owner, its wildcard is the result
    std::optional<AttributeWildcard> SchemaBuilder::attributeGroupWildcard(const Element& reference,
        ComplexType& owner, std::size_t depth, std::set<const Element*>& uses)
    {
        std::string name = attributeOr(reference, "ref", "");
        const Definition* group = referencedDefinition(reference, "attributeGroup",
            resolveQName(reference, name));

        if (group == nullptr)
            fail(reference, i18n::format(i18n::Message::SCHEMA_ATTRIBUTE_GROUP_MISSING, {name}));
        return buildAttributes(*group->element, *group->source, owner, depth + 1, &uses);
    }

    /*
    ** Использование атрибута: имя и пространство имён, тип (атрибут type,
    ** анонимный xs:simpleType или anySimpleType), use, default и fixed.
    ** Для ref тип и ограничения берутся из глобального объявления.
    **
    ** An attribute use: the name and the namespace, the type (the type attribute,
    ** an anonymous xs:simpleType or anySimpleType), use, default and fixed.
    ** For ref the type and the constraints are taken from the global declaration.
    ** Тип атрибута — простой и к этому моменту достроен, поэтому default / fixed
    ** проверяются по нему сразу.
    **
    ** The type of an attribute is simple and complete by this moment, so default / fixed
    ** are checked by it at once.
    */
    AttributeUse SchemaBuilder::buildAttributeUse(const Element& definition, const SchemaSource& source,
        bool global)
    {
        AttributeUse use;
        const SchemaSource* typeSource = &source;

        checkAttributeForm(definition, source, global);
        use.name = attributeOr(definition, "name", "");
        use.namespaceUri = localNamespace(definition, source, true);
        if (global)
            use.namespaceUri = source.targetNamespace;
        const Element& typed = resolveAttributeReference(definition, use, typeSource);
        use.type = builtinType("anySimpleType");
        if (typed.hasAttribute("type") || firstSchemaChild(typed, "simpleType") != nullptr)
            use.type = simpleTypeReference(typed, "type", *typeSource);
        std::string usage = attributeOr(definition, "use", "optional");
        use.required = usage == "required";
        use.prohibited = usage == "prohibited";
        if (&typed != &definition)
            readValueConstraints(typed, use.defaultValue, use.fixedValue);
        auto original = use.fixedValue;
        readValueConstraints(definition, use.defaultValue, use.fixedValue);
        if (original && (definition.hasAttribute("default") ||
            (use.fixedValue && !valuesEqual(*use.type, *original, *use.fixedValue))))
            fail(definition, i18n::format(i18n::Message::SCHEMA_INVALID_ATTRIBUTE, {"fixed", use.name}));
        checkValueConstraints(definition, TypeRef{use.type, nullptr}, use.defaultValue, use.fixedValue);
        return use;
    }

    // ref="p:name" -> глобальный атрибут (или встроенный атрибут пространства xml:)
    // ref="p:name" -> a global attribute (or a built-in attribute of the xml: namespace)
    const Element& SchemaBuilder::resolveAttributeReference(const Element& definition, AttributeUse& use,
        const SchemaSource*& typeSource)
    {
        std::optional<std::string> reference = definition.getAttribute("ref");

        if (!reference.has_value())
            return definition;
        QualifiedKey key = resolveQName(definition, reference.value());
        const Definition* target = findDefinition("attribute", key);
        if (target == nullptr && key.first != XML_NAMESPACE_URI)
            fail(definition, i18n::format(i18n::Message::SCHEMA_ATTRIBUTE_UNDECLARED, {reference.value()}));
        use.name = key.second;
        use.namespaceUri = key.first;
        if (target == nullptr)
            return definition;
        typeSource = target->source;
        return *target->element;
    }

    // Разные локальные объявления должны иметь разные имена.
    // Distinct local uses must have distinct expanded names.
    void SchemaBuilder::addAttribute(ComplexType& owner, AttributeUse use) const
    {
        for (const AttributeUse& existing : owner.attributes)
            if (existing.name == use.name && existing.namespaceUri == use.namespaceUri)
                throw DomException(DomErrorCode::SCHEMA_ERROR,
                    i18n::format(i18n::Message::SCHEMA_REDEFINITION, {"attribute", use.name}));
        owner.attributes.push_back(std::move(use));
    }
}
