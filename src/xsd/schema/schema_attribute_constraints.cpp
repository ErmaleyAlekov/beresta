#include "xsd/internal/schema_constraints.hpp"
#include "xsd/internal/attribute_wildcards.hpp"
#include "xsd/internal/type_derivation.hpp"

namespace beresta::xsd::detail
{
    // Объявления с одним расширенным именем имеют один тип.
    // Declarations sharing an expanded name must have the same type.
    bool consistentElements(const ComplexType& type)
    {
        std::map<std::pair<std::string, std::string>, TypeRef> declarations;
        for (const auto* element : activeElements(type))
        {
            auto key = std::make_pair(element->namespaceUri, element->name);
            auto entry = declarations.emplace(key, element->type);
            if (!entry.second && !sameType(entry.first->second, element->type)) return false;
        }
        return true;
    }

    // Переопределение без ссылки на исходную группу является ограничением.
    // A redefinition without a self reference must restrict the original group.
    bool coveredNames(const ComplexType& type, const ComplexType& base)
    {
        if (base.hasElementWildcard) return true;
        auto permitted = activeElements(base);
        for (const auto* item : activeElements(type))
        {
            bool found = false;
            for (const auto* allowed : permitted)
            {
                if (content::isSubstitute(allowed->substitutes, {item->name, item->name, item->namespaceUri})) found = true;
                if (item->name == allowed->name && item->namespaceUri == allowed->namespaceUri) found = true;
            }
            if (!found) return false;
        }
        return true;
    }

    // Сужение пространства имён и режима проверки. / Narrow namespace and processing constraints.
    static bool subset(const AttributeWildcard& derived, const AttributeWildcard& base)
    {
        using content::WildcardMode;
        if (derived.process > base.process) return false;
        if (base.mode == WildcardMode::ANY_NAMESPACE) return true;
        if (derived.mode == WildcardMode::ANY_NAMESPACE) return false;
        if (derived.mode == WildcardMode::OTHER_NAMESPACE)
            return base.mode == derived.mode && (base.excluded.empty() || base.excluded == derived.excluded);
        for (const auto& uri : derived.namespaces)
            if (!wildcardAllows(base, uri)) return false;
        return true;
    }

    // Сопоставление по расширенному имени. / Match attribute uses by expanded name.
    static const AttributeUse* matching(const ComplexType& owner, const AttributeUse& use)
    {
        for (const auto& candidate : owner.attributes)
            if (candidate.name == use.name && candidate.namespaceUri == use.namespaceUri && !candidate.prohibited)
                return &candidate;
        return nullptr;
    }

    // Проверяется до добавления унаследованных атрибутов.
    // Check before adding inherited attribute uses.
    bool restrictsAttributes(const ComplexType& type, const ComplexType& base, bool inherits)
    {
        if (!inherits)
            for (const auto& use : base.attributes)
                if (use.required && !matching(type, use)) return false;
        if (type.anyAttribute && (!base.anyAttribute || !subset(type.attributeWildcard, base.attributeWildcard)))
            return false;
        for (const auto& use : type.attributes)
        {
            const auto* original = matching(base, use);
            if (original && original->required && (!use.required || use.prohibited)) return false;
            if (use.prohibited) continue;
            if (!original)
            {
                if (!base.anyAttribute || !wildcardAllows(base.attributeWildcard, use.namespaceUri)) return false;
                continue;
            }
            if (!isDerivedFrom({use.type, nullptr}, {original->type, nullptr}, 0)) return false;
            if (original->fixedValue && (!use.fixedValue ||
                !valuesEqual(*original->type, *original->fixedValue, *use.fixedValue))) return false;
        }
        return true;
    }
}
