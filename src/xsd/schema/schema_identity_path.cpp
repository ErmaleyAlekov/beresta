#include "xsd/internal/schema_grammar.hpp"
#include "core/element.hpp"
#include "utils/qualified_name.hpp"

namespace beresta::xsd::detail
{
    using PathView = std::string_view;

    // Пробелы допустимы между токенами. / Whitespace may separate tokens.
    static PathView trimmed(PathView text)
    {
        constexpr PathView space = " \t\r\n";
        auto first = text.find_first_not_of(space);
        if (first == PathView::npos) return {};
        return text.substr(first, text.find_last_not_of(space) - first + 1);
    }

    // Разрешение префикса на самом selector или field. / Resolve prefixes on the path element.
    static bool nameTest(const Element& part, PathView name)
    {
        if (name == "*") return true;
        auto colon = name.find(':');
        if (colon == PathView::npos) return utils::isValidQualifiedName(name);
        auto prefix = name.substr(0, colon);
        if (prefix.empty() || !part.lookupNamespaceURI(std::string(prefix))) return false;
        if (name.substr(colon + 1) == "*") return utils::isValidQualifiedName(prefix);
        return utils::isValidQualifiedName(name);
    }

    // Ось атрибутов доступна только в конце поля. / Only fields can end in an attribute step.
    static bool validStep(const Element& part, PathView step, bool last)
    {
        if (step == ".") return true;
        bool attribute = !step.empty() && step.front() == '@';
        auto axis = step.find("::");
        if (axis != PathView::npos)
        {
            auto kind = trimmed(step.substr(0, axis));
            if (kind != "child" && kind != "attribute") return false;
            attribute = kind == "attribute";
            step = trimmed(step.substr(axis + 2));
        }
        else if (attribute) step = trimmed(step.substr(1));
        if (attribute && (!last || part.getLocalName() != "field")) return false;
        return nameTest(part, step);
    }

    // Сокращение .// допустимо лишь в начале ветви. / Only an initial .// is permitted.
    static bool validBranch(const Element& part, PathView branch)
    {
        if (!branch.empty() && branch.front() == '.')
        {
            auto tail = trimmed(branch.substr(1));
            if (tail.substr(0, 2) == "//") branch = tail.substr(2);
        }
        for (;;)
        {
            auto slash = branch.find('/');
            if (!validStep(part, trimmed(branch.substr(0, slash)), slash == PathView::npos)) return false;
            if (slash == PathView::npos) return true;
            branch.remove_prefix(slash + 1);
        }
    }

    // Подмножество XPath узлов идентичности. / Identity constraint XPath subset.
    bool validIdentityPath(const Element& part, PathView path)
    {
        for (;;)
        {
            auto bar = path.find('|');
            if (!validBranch(part, trimmed(path.substr(0, bar)))) return false;
            if (bar == PathView::npos) return true;
            path.remove_prefix(bar + 1);
        }
    }
}
