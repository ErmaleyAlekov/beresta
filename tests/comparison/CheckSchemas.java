import java.io.*;
import java.nio.file.*;
import java.util.*;
import javax.xml.XMLConstants;
import javax.xml.validation.SchemaFactory;
import org.xml.sax.*;
import org.xml.sax.helpers.DefaultHandler;

// Собираем ошибки всех схем по очереди / Collect errors one schema at a time.
class CheckSchemas extends DefaultHandler {
    final List<String> errors = new ArrayList<>();
    final List<String> warnings = new ArrayList<>();

    public void error(SAXParseException e) {
        errors.add(e.getLineNumber() + " " + e.getMessage());
    }

    public void warning(SAXParseException e) {
        warnings.add(e.getMessage());
    }

    static void check(Path file) throws Exception {
        var handler = new CheckSchemas();
        var factory = SchemaFactory.newDefaultInstance();
        factory.setFeature("http://apache.org/xml/features/validation/schema-full-checking", true);
        factory.setProperty(XMLConstants.ACCESS_EXTERNAL_DTD, "");
        factory.setProperty(XMLConstants.ACCESS_EXTERNAL_SCHEMA, "file");
        factory.setErrorHandler(handler);
        try {
            factory.newSchema(file.toFile());
        } catch (SAXParseException e) {
            handler.error(e);
        }
        String result = String.join(" | ", handler.errors) + "\t" + String.join(" | ", handler.warnings);
        System.out.println(result.replace('\r', ' ').replace('\n', ' '));
    }

    public static void main(String[] args) throws Exception {
        Locale.setDefault(Locale.US);
        System.err.println(Runtime.version() + " " + SchemaFactory.newDefaultInstance().getClass());
        try (var input = new BufferedReader(new InputStreamReader(System.in, "UTF-8"))) {
            String path;
            while ((path = input.readLine()) != null) check(Path.of(path));
        }
    }
}
