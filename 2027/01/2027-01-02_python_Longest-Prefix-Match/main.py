import ipaddress
from typing import Optional


def find_route(routes: list[tuple[str, str]], destination: str) -> Optional[str]:
	destination_ip = ipaddress.IPv4Address(destination)
	best_interface = None
	best_prefix_length = -1

	for network_cidr, interface in routes:
		network = ipaddress.IPv4Network(network_cidr, strict=False)
		if destination_ip in network and network.prefixlen > best_prefix_length:
			best_interface = interface
			best_prefix_length = network.prefixlen

	return best_interface


if __name__ == "__main__":

    routes = [
        ("0.0.0.0/0", "eth0"),
        ("192.168.0.0/16", "eth1"),
        ("192.168.1.0/24", "eth2"),
        ("10.0.0.0/8", "eth3")
    ]
	
    print(find_route(routes, "192.168.1.42"))
    # => "eth2"

    print(find_route(routes, "192.168.2.10"))
    # => "eth1"

    print(find_route(routes, "10.20.30.40"))
    # => "eth3"

    print(find_route(routes, "8.8.8.8"))
    # => "eth0"

    print(find_route([], "8.8.8.8"))
    # => None