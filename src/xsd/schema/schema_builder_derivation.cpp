#include "xsd/internal/schema_builder.hpp"
#include "xsd/internal/schema_constraints.hpp"
#include "xsd/internal/type_derivation.hpp"
#include "i18n/i18n.hpp"
#include <algorithm>

#include <utility>

namespace beresta::xsd::detail
{
    // При ограничении явно заданные атрибуты заменяют унаследованные.
    // Explicit uses in a restriction replace inherited uses.
    bool SchemaBuilder::inheritUses(ComplexType& type, const ComplexType& base, bool extension)
    {
        if (!extension && !restrictsAttributes(type, base)) return false;
        for (const auto& use : base.attributes)
        {
            auto same = [&](const AttributeUse& local) {
                return local.namespaceUri == use.namespaceUri && local.name == use.name;
            };
            QualifiedKey key{use.namespaceUri, use.name};
            auto origin = _attributeOrigins[&base].at(key);
            if (std::none_of(type.attributes.begin(), type.attributes.end(), same))
            {
                type.attributes.push_back(use);
                _attributeOrigins[&type][key] = origin;
            }
            else if (extension && !use.prohibited && _attributeOrigins[&type].at(key) != origin)
                return false;
        }
        return true;
    }

    /*
    ** xs:simpleContent: текст простого типа + атрибуты. Расширение берёт
    ** тип текста как есть; ограничение создаёт производный простой тип
    ** с фасетами из xs:restriction. Атрибуты базового типа наследуются.
    ** Свои утверждения xs:assert идут после унаследованных (completeBase).
    **
    ** xs:simpleContent: text of a simple type + attributes. An extension takes
    ** the text type as is; a restriction creates a derived simple type
    ** with the facets from xs:restriction. The attributes of the base type are inherited.
    ** Own xs:assert assertions follow the inherited ones (completeBase).
    */
    void SchemaBuilder::buildSimpleContent(ComplexType& type, const Element& simpleContent,
        const SchemaSource& source)
    {
        bool extension = false;
        const Element& derivation = derivationOf(simpleContent, extension);
        const ComplexType* complexBase = completeBase(derivation, extension, type);

        const Element* nested = firstSchemaChild(derivation, "simpleType");
        if (!validSimpleBase(type.baseType, extension, nested != nullptr))
            fail(derivation, i18n::format(i18n::Message::SCHEMA_INVALID_ATTRIBUTE, {"base", "src-ct.2"}));
        type.content = ContentType::SIMPLE_CONTENT;
        type.simpleContent = type.baseType.simple;
        if (complexBase != nullptr)
        {
            type.simpleContent = complexBase->simpleContent;
        }
        if (type.simpleContent == nullptr)
            type.simpleContent = builtinType("anySimpleType");
        if (!extension)
        {
            if (nested != nullptr)
                type.simpleContent = buildSimpleType(*nested, source, QualifiedKey());
            if (complexBase->simpleContent && !isDerivedFrom({type.simpleContent, nullptr}, {complexBase->simpleContent, nullptr}, 0))
                fail(derivation, i18n::format(i18n::Message::SCHEMA_INVALID_ATTRIBUTE, {"base", "derivation-ok-restriction.5.2"}));
            if (type.simpleContent == builtinType("anySimpleType") && firstSchemaChild(derivation, "minLength"))
                fail(derivation, i18n::format(i18n::Message::SCHEMA_FACET_INVALID, {"minLength"}));
            // Тип текста — ограничение прежнего: база запоминается для проверки наследования
            // The text type is a restriction of the former one: the base is remembered for derivation checks
            _schema._simpleTypes.push_back(*type.simpleContent);
            SimpleType& restricted = _schema._simpleTypes.back();
            restricted.baseType = type.simpleContent;
            restricted.finalSet = 0;
            applyFacets(restricted, derivation, source);
            type.simpleContent = &restricted;
        }
        applyAttributeWildcard(type, buildAttributes(derivation, source, type, 0));
        if (complexBase && !inheritUses(type, *complexBase, extension))
            fail(derivation, i18n::format(i18n::Message::SCHEMA_INVALID_ATTRIBUTE, {"base", "derivation-ok-restriction"}));
        if (extension && complexBase != nullptr)
            inheritAttributeWildcard(type, *complexBase, derivation);
        readAssertions(derivation, source, type);
    }

    /*
    ** xs:complexContent: расширение дописывает собственную модель ПОСЛЕ
    ** модели базового типа и добавляет атрибуты; ограничение задаёт
    ** модель заново, сохраняя базовые атрибуты (если их не переопределили).
    **
    ** xs:complexContent: an extension appends its own model AFTER the
    ** model of the base type and adds attributes; a restriction defines the
    ** model anew, keeping the base attributes (unless they are overridden).
    */
    void SchemaBuilder::buildComplexContent(ComplexType& type, const Element& complexContent,
        const SchemaSource& source, bool mixed)
    {
        bool extension = false;
        const Element& derivation = derivationOf(complexContent, extension);
        const ComplexType* complexBase = completeBase(derivation, extension, type);

        mixed = booleanAttribute(complexContent, "mixed", mixed);
        if (type.baseType.simple)
            fail(derivation, i18n::format(i18n::Message::SCHEMA_INVALID_ATTRIBUTE, {"base", "src-ct.1"}));
        if (complexBase != nullptr)
        {
            // Листья базовой модели ссылаются на объявления и шаблоны базы по номерам — они идут первыми
            // The leaves of the base model refer to the base's declarations and wildcards by numbers — they go first
            if (extension)
                type.elements = complexBase->elements;
            if (extension)
                type.wildcards = complexBase->wildcards;
        }
        buildTypeBody(type, derivation, source, mixed);
        if (complexBase && (!inheritUses(type, *complexBase, extension) ||
            !(extension ? validExtension(type, *complexBase) : restrictsContent(type, *complexBase))))
            fail(derivation, i18n::format(i18n::Message::SCHEMA_INVALID_ATTRIBUTE,
                {"base", extension ? "cos-ct-extends" : "derivation-ok-restriction"}));
        if (extension && complexBase && !type.hasParticle && type.content == ContentType::EMPTY_CONTENT)
        {
            type.content = complexBase->content;
            type.simpleContent = complexBase->simpleContent;
        }
        if (extension && complexBase != nullptr)
            inheritAttributeWildcard(type, *complexBase, derivation);
        if (extension && complexBase != nullptr && complexBase->hasParticle)
            prependBaseParticle(type, *complexBase);
    }

    // Модель расширения = последовательность (модель базового типа, собственная модель)
    // The extension model = a sequence (the base type model, the own model)
    void SchemaBuilder::prependBaseParticle(ComplexType& type, const ComplexType& base)
    {
        content::Particle combined;
        if (base.particle.kind == content::ParticleKind::ALL)
        {
            combined = base.particle;
            if (type.hasParticle)
                combined.children.insert(combined.children.end(), type.particle.children.begin(), type.particle.children.end());
            type.particle = std::move(combined);
            type.hasParticle = true;
            return;
        }

        combined.children.push_back(base.particle);
        if (type.hasParticle)
            combined.children.push_back(std::move(type.particle));
        type.particle = std::move(combined);
        type.hasParticle = true;
        if (type.content == ContentType::EMPTY_CONTENT)
            type.content = base.content;
    }
}
