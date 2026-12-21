import ipaddress


def filter_ips(network, addresses):
	subnet = ipaddress.ip_network(network)
	return [address for address in addresses if ipaddress.ip_address(address) in subnet]


if __name__ == "__main__":
	network = "192.168.1.0/26"
	addresses = [
		"192.168.1.10",
		"192.168.1.63",
		"192.168.1.64",
		"192.168.2.20",
	]
	print(filter_ips(network, addresses))


