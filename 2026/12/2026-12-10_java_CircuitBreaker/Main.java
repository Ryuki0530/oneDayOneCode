class CircuitBreaker {
	public enum State {
		CLOSED,
		OPEN,
		HALF_OPEN
	}

	private final int failureThreshold;
	private final long recoveryTimeoutMs;
	private State state = State.CLOSED;
	private int failureCount;
	private long openedAt;

	public CircuitBreaker(int failureThreshold, long recoveryTimeoutMs) {
		if (failureThreshold <= 0 || recoveryTimeoutMs <= 0) {
			throw new IllegalArgumentException("Threshold and timeout must be positive");
		}
		this.failureThreshold = failureThreshold;
		this.recoveryTimeoutMs = recoveryTimeoutMs;
	}

	public boolean allowRequest(long currentTime) {
		if (state == State.CLOSED) {
			return true;
		}
		if (state == State.OPEN && currentTime - openedAt >= recoveryTimeoutMs) {
			state = State.HALF_OPEN;
			return true;
		}
		return false;
	}

	public void recordSuccess() {
		if (state == State.CLOSED || state == State.HALF_OPEN) {
			state = State.CLOSED;
			failureCount = 0;
		}
	}

	public void recordFailure(long currentTime) {
		if (state == State.CLOSED) {
			failureCount++;
			if (failureCount >= failureThreshold) {
				state = State.OPEN;
				openedAt = currentTime;
			}
		} else if (state == State.HALF_OPEN) {
			failureCount++;
			state = State.OPEN;
			openedAt = currentTime;
		}
	}

	public State getState() {
		return state;
	}

	public int getFailureCount() {
		return failureCount;
	}
}

public class Main {
    public static void main(String[] args) {
        CircuitBreaker cb = new CircuitBreaker(3, 1000);

        System.out.println(cb.getState());          // CLOSED

        cb.recordFailure(0);
        cb.recordFailure(100);
        cb.recordFailure(200);

        System.out.println(cb.getState());          // OPEN
        System.out.println(cb.getFailureCount());   // 3
        System.out.println(cb.allowRequest(500));   // false

        System.out.println(cb.allowRequest(1200));  // true
        System.out.println(cb.getState());          // HALF_OPEN
        System.out.println(cb.allowRequest(1201));  // false

        cb.recordFailure(1300);

        System.out.println(cb.getState());          // OPEN
        System.out.println(cb.allowRequest(2000));  // false
        System.out.println(cb.allowRequest(2300));  // true

        cb.recordSuccess();

        System.out.println(cb.getState());          // CLOSED
        System.out.println(cb.getFailureCount());   // 0
        System.out.println(cb.allowRequest(2400));  // true
    }
}