#include <cstdint>
#include <exception>
#include <iostream>
#include <limits>
#include <span>
#include <stdexcept>
#include <string>

#include <tbaricault/cli.hpp>
#include <tbaricault/sockets.hpp>

#include "Network/TcpConnection.hpp"
#include "Window/ZappyWindow.hpp"

int Callback(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
	const int vPort = aCommand.getArg<tbaricault::cli::Optional<int>>("port").getValue();
	const std::string vHostname =
		aCommand.getArg<tbaricault::cli::Optional<std::string>>("hostname").getValue();
	if (vPort < 1 || vPort > std::numeric_limits<std::uint16_t>::max())
		throw std::invalid_argument("Port must be between 1 and 65535.");

	tbaricault::sockets::Runtime vSocketsRuntime;
	if (!vSocketsRuntime)
		throw std::runtime_error("Failed to initialize the sockets runtime.");

	TcpConnection vConnection(vHostname, static_cast<std::uint16_t>(vPort));
	ZappyWindow vWindow(vConnection, vHostname, static_cast<std::uint16_t>(vPort));
	vWindow.Run();
	return 0;
}

int main(int aArgc, char **aArgv)
{
	try
	{
		return tbaricault::cli::run(
			tbaricault::cli::Command()
				.setName(aArgv[0])
				.setDescription("Zappy graphical monitor")
				.setCallback(Callback)
				.add(tbaricault::cli::Optional<int>()
					.setName("port")
					.setShort('p')
					.setValueName("port")
					.setDescription("Server port")
					.setDefault(7373))
				.add(tbaricault::cli::Optional<std::string>()
					.setName("hostname")
					.setShort('H')
					.setValueName("hostname")
					.setDescription("Server hostname")
					.setDefault("localhost")),
			std::span(aArgv + 1, aArgc - 1)
		);
	}
	catch (const std::bad_alloc &)
	{
		std::cerr << "Error : program ran out of memory" << std::endl;
		return 1;
	}
	catch (const std::exception &aError)
	{
		std::cerr << "Error : " << aError.what() << std::endl;
		return 1;
	}
}
