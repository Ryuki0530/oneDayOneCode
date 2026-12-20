import java.util.Map;
import java.util.regex.Matcher;
import java.util.regex.Pattern;


class TemplateEngine {
	private static final Pattern PLACEHOLDER_PATTERN =
			Pattern.compile("\\$\\{([A-Za-z0-9_]+)\\}");

	public static String render(String template, Map<String, String> variables) {
		Matcher matcher = PLACEHOLDER_PATTERN.matcher(template);
		StringBuffer result = new StringBuffer();

		while (matcher.find()) {
			String key = matcher.group(1);
			String value = variables.get(key);
			String replacement = value == null ? matcher.group() : value;
			matcher.appendReplacement(result, Matcher.quoteReplacement(replacement));
		}

		matcher.appendTail(result);
		return result.toString();
	}
}

public class Main {
	public static void main(String[] args) {
		Map<String, String> variables = Map.of(
				"device", "ECU-01",
				"status", "ACTIVE",
				"cpu", "35%"
		);

		String template =
				"[${device}] Status: ${status}, CPU: ${cpu}, ID: ${id}";

		System.out.println(TemplateEngine.render(template, variables));
	}
}
