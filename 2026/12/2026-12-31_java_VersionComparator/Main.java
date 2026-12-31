import java.util.Comparator;

public class Main {
	public static class VersionComparator implements Comparator<String> {
		@Override
		public int compare(String v1, String v2) {
			int[] first = parse(v1);
			int[] second = parse(v2);

			for (int i = 0; i < Math.max(first.length, second.length); i++) {
				int left = i < first.length ? first[i] : 0;
				int right = i < second.length ? second[i] : 0;
				int comparison = Integer.compare(left, right);
				if (comparison != 0) {
					return comparison;
				}
			}
			return 0;
		}

		private int[] parse(String version) {
			if (version == null) {
				throw new IllegalArgumentException("Version must not be null");
			}

			String[] parts = version.split("\\.", -1);
			if (parts.length < 1 || parts.length > 3) {
				throw new IllegalArgumentException("Version must have 1 to 3 components");
			}

			int[] values = new int[parts.length];
			for (int i = 0; i < parts.length; i++) {
				if (parts[i].isEmpty()) {
					throw new IllegalArgumentException("Version components must not be empty");
				}
				for (int j = 0; j < parts[i].length(); j++) {
					if (!Character.isDigit(parts[i].charAt(j))) {
						throw new IllegalArgumentException("Version components must be non-negative integers");
					}
				}
				try {
					values[i] = Integer.parseInt(parts[i]);
				} catch (NumberFormatException e) {
					throw new IllegalArgumentException("Version component is outside the int range", e);
				}
			}
			return values;
		}
	}

	public static void main(String[] args) {
		VersionComparator comparator = new VersionComparator();

		System.out.println(comparator.compare("1.2", "1.10"));
		System.out.println(comparator.compare("2.0", "1.9.9"));
		System.out.println(comparator.compare("1.2", "1.2.0"));
		System.out.println(comparator.compare("1.0.3", "1.0.2"));

		try {
			comparator.compare("1.a", "1.2");
		} catch (IllegalArgumentException e) {
			System.out.println(e.getMessage());
		}
	}
}
