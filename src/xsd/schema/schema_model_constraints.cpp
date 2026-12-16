#include "xsd/internal/schema_constraints.hpp"
#include "xsd/internal/type_derivation.hpp"
#include "content/content_cursor.hpp"

namespace beresta::xsd::detail
{
    using Term = content::Particle;
    using Kind = content::ParticleKind;
    using Starts = std::vector<const Term*>;

    // В версии 1.1 конкретное имя приоритетнее подстановочного знака.
    // XSD 1.1 gives element particles priority over wildcards.
    static bool overlap(const Term& a, const Term& b)
    {
        if (a.kind != b.kind || &a == &b) return false;
        if (a.kind == Kind::ELEMENT)
        {
            if (content::particleAccepts(a, {b.name, b.name, b.namespaceUri})) return true;
            if (b.substitutes)
                for (const auto& item : *b.substitutes)
                    if (content::particleAccepts(a, {item.localName, item.localName, item.namespaceUri})) return true;
            return false;
        }
        if (a.wildcardMode == content::WildcardMode::NAMESPACE_LIST)
        {
            for (const auto& uri : a.wildcardNamespaces)
                if (content::particleAccepts(b, {"x", "x", uri})) return true;
            return false;
        }
        return b.wildcardMode != content::WildcardMode::NAMESPACE_LIST || overlap(b, a);
    }

    // Возможные первые частицы без размножения по maxOccurs.
    // Collect possible first particles without expanding occurrence ranges.
    static void first(const Term& term, Starts& out)
    {
        if (!term.maxOccurs) return;
        if (term.kind == Kind::ELEMENT || term.kind == Kind::WILDCARD)
            out.push_back(&term);
        else for (const auto& child : term.children)
        {
            first(child, out);
            if (term.kind == Kind::SEQUENCE && child.maxOccurs && child.minOccurs &&
                !content::isNullableOnce(child)) break;
        }
    }

    static bool disjoint(const Starts& a, const Starts& b)
    {
        for (const auto* left : a)
            for (const auto* right : b)
                if (overlap(*left, *right)) return false;
        return true;
    }

    // В последовательности проверяем конкуренцию с продолжением справа налево.
    // Scan sequences right to left for competition with the following particles.
    static bool deterministic(const Term& term, const Starts& after)
    {
        if (!term.maxOccurs) return true;
        Starts initial;
        first(term, initial);
        if ((term.minOccurs < term.maxOccurs || content::isNullableOnce(term)) &&
            !disjoint(initial, after)) return false;
        Starts next = after;
        if (term.maxOccurs > 1) next.insert(next.end(), initial.begin(), initial.end());
        Starts choices;
        for (auto it = term.children.rbegin(); it != term.children.rend(); ++it)
        {
            if (!it->maxOccurs) continue;
            if (!deterministic(*it, next)) return false;
            if (term.kind == Kind::SEQUENCE)
            {
                if (it->minOccurs && !content::isNullableOnce(*it)) next.clear();
                first(*it, next);
                continue;
            }
            Starts branch;
            first(*it, branch);
            if (!disjoint(branch, choices)) return false;
            choices.insert(choices.end(), branch.begin(), branch.end());
        }
        return true;
    }

    // Объявления, оставшиеся в модели после исключения частиц с нулевой кратностью.
    // Declarations remaining after zero-occurrence particles have been removed.
    std::vector<const ElementDecl*> activeElements(const ComplexType& type)
    {
        std::vector<const ElementDecl*> elements;
        Starts pending{&type.particle};
        while (!pending.empty())
        {
            const auto* term = pending.back();
            pending.pop_back();
            if (!term->maxOccurs) continue;
            for (const auto& child : term->children) pending.push_back(&child);
            if (term->kind != Kind::ELEMENT) continue;
            elements.push_back(type.elements.at(term->slot));
        }
        return elements;
    }

    // Однозначность выбора частицы. / Unique particle attribution.
    bool deterministicModel(const ComplexType& type)
    {
        return !type.hasParticle || deterministic(type.particle, {});
    }
}
