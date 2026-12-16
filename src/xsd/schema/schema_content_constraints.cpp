#include "xsd/internal/schema_constraints.hpp"
#include "content/content_cursor.hpp"
#include "xsd/internal/type_derivation.hpp"
#include <set>

namespace beresta::xsd::detail
{
    // Списки не могут содержать списки даже через объединение. / No nested lists via unions.
    bool validListItem(const SimpleType& item)
    {
        std::vector<const SimpleType*> pending{&item};
        std::set<const SimpleType*> seen;
        while (!pending.empty())
        {
            const auto* current = pending.back();
            pending.pop_back();
            if (!seen.insert(current).second) continue;
            if (current->variety == Variety::LIST) return false;
            if (current->variety == Variety::UNION)
                pending.insert(pending.end(), current->memberTypes.begin(), current->memberTypes.end());
        }
        return true;
    }

    // Допустимость пустой последовательности. / Whether the model accepts empty input.
    static bool emptiable(const ComplexType& type)
    {
        return !type.hasParticle || !type.particle.minOccurs || content::isNullableOnce(type.particle);
    }

    // База простого содержимого. / Simple content base.
    bool validSimpleBase(TypeRef base, bool extension, bool nested)
    {
        if (base.simple) return extension;
        if (!base.complex) return false;
        if (base.complex->simpleContent) return true;
        return !extension && nested && base.complex->content == ContentType::MIXED_CONTENT && emptiable(*base.complex);
    }

    // Расширение all возможно лишь посредством all. / Only another all can extend all.
    bool validExtension(const ComplexType& type, const ComplexType& base)
    {
        if (base.simpleContent) return !type.hasParticle && type.content == ContentType::EMPTY_CONTENT;
        if (base.content == ContentType::EMPTY_CONTENT) return true;
        if (!type.hasParticle) return type.content == ContentType::EMPTY_CONTENT || type.content == base.content;
        if (type.content != base.content) return false;
        if (!base.hasParticle) return true;
        bool all = type.particle.kind == content::ParticleKind::ALL;
        if (all != (base.particle.kind == content::ParticleKind::ALL)) return false;
        return !all || type.particle.minOccurs == base.particle.minOccurs;
    }

    // Не ослабляем ограничение содержимого. / A restriction cannot relax the content model.
    bool restrictsContent(const ComplexType& type, const ComplexType& base)
    {
        if (base.simpleContent) return false;
        if (type.content == ContentType::MIXED_CONTENT && base.content != ContentType::MIXED_CONTENT)
            return false;
        if (emptiable(type) && !emptiable(base)) return false;
        if (type.hasParticle && !base.hasParticle) return false;
        if (type.wildcards.size() == 1 && base.wildcards.size() == 1 &&
            type.wildcards.front() > base.wildcards.front()) return false;
        return true;
    }
}
