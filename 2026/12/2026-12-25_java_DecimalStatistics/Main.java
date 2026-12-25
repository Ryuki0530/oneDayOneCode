import java.math.BigDecimal;
import java.math.RoundingMode;

class DecimalStatistics {
	private BigDecimal sum = BigDecimal.ZERO;
	private int count;

	public void add(String value) {
		sum = sum.add(new BigDecimal(value));
		count++;
	}

	public BigDecimal getSum() {
		return sum;
	}

	public BigDecimal getAverage(int scale) {
		if (count == 0) {
			throw new IllegalStateException("No values have been added");
		}
		return sum.divide(BigDecimal.valueOf(count), scale, RoundingMode.HALF_UP);
	}

	public int getCount() {
		return count;
	}

	public void clear() {
		sum = BigDecimal.ZERO;
		count = 0;
	}
}

public class Main {
	public static void main(String[] args) {
		DecimalStatistics statistics = new DecimalStatistics();
		statistics.add("0.1");
		statistics.add("0.2");
		statistics.add("0.4");

		System.out.println("Sum: " + statistics.getSum());
		System.out.println("Average (2): " + statistics.getAverage(2));
		System.out.println("Average (4): " + statistics.getAverage(4));
		System.out.println("Count: " + statistics.getCount());

		statistics.clear();

		System.out.println("After clear - Sum: " + statistics.getSum());
		System.out.println("After clear - Count: " + statistics.getCount());
		
        try {
			statistics.getAverage(2);
		} catch (IllegalStateException e) {
			System.out.println("Average after clear: IllegalStateException");
		}
	}
}
