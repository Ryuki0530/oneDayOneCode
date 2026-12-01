import java.util.ArrayList;
import java.util.List;

public class Main {
	static class SensorRecord {
		final int sensorId;
		final int measurement;

		SensorRecord(int sensorId, int measurement) {
			this.sensorId = sensorId;
			this.measurement = measurement;
		}
	}

	static List<SensorRecord> decode(byte[] data) {
		if (data.length == 0) {
			throw new IllegalArgumentException("Input must contain a record count");
		}

		int recordCount = data[0] & 0xFF;
		if (data.length != 1 + recordCount * 3) {
			throw new IllegalArgumentException("Input length does not match record count");
		}

		List<SensorRecord> records = new ArrayList<>(recordCount);
		for (int i = 0; i < recordCount; i++) {
			int offset = 1 + i * 3;
			int sensorId = data[offset] & 0xFF;
			int measurement = (short) (((data[offset + 1] & 0xFF) << 8)
					| (data[offset + 2] & 0xFF));
			records.add(new SensorRecord(sensorId, measurement));
		}
		return records;
	}

	public static void main(String[] args) {
		byte[] example = {
				0x03, 0x01, 0x00, (byte) 0xFA,
				(byte) 0xFF, (byte) 0xFF, (byte) 0x9C,
				(byte) 0x80, 0x01, 0x2C
		};
		for (SensorRecord record : decode(example)) {
			System.out.println(record.sensorId + " " + record.measurement);
		}

		if (!decode(new byte[]{0x00}).isEmpty()) {
			throw new AssertionError("Expected an empty list for zero records");
		}
		expectInvalid(new byte[]{0x01, 0x05, 0x00});
		expectInvalid(new byte[]{0x00, (byte) 0xFF});
	}

	private static void expectInvalid(byte[] data) {
		try {
			decode(data);
		} catch (IllegalArgumentException expected) {
			return;
		}
		throw new AssertionError("Expected IllegalArgumentException");
	}
}
