#include "metro.h"
#include "transfer.h"
#include "hub.h"
#include <iostream>


namespace MetroApp
{
	Metro::~Metro()
	{
		for (auto i = lines.begin(); i != lines.end(); i++)
		{
			delete* i;
		}
	}

	std::vector<MetroLine*>& Metro::getLines()
	{
		return lines;
	}

	void Metro::addLine(MetroLine* line) 
	{
		if (!line) return;
		lines.push_back(line);
	}

	SimpleStation* Metro::findStation(const std::string& station_name, MetroLine*& found_line)
	{
		for (auto i = lines.begin(); i != lines.end(); i++)
		{
			try
			{
				size_t index = (*i)->getTableOfStations().findElement(station_name);
				found_line = *i;
				return (*i)->getTableOfStations().getElement(index);
			}
			catch (const std::invalid_argument&)
			{
				continue;
			}
		}

		found_line = nullptr;
		return nullptr;
	}

	void Metro::deleteLine(const std::string& line_name) 
	{
		for (auto i = lines.begin(); i != lines.end(); i++)
		{
			if ((*i)->getName() == line_name)
			{
				delete* i;           
				i = lines.erase(i); 
				break;
			}
		}
	}

	void Metro::deleteStation(const std::string& line_name, const std::string& station_name)
	{
		MetroLine* found_line = nullptr;

		for (size_t line_idx = 0; line_idx < lines.size(); line_idx++)
		{
			if (lines[line_idx] && lines[line_idx]->getName() == line_name)
			{
				found_line = lines[line_idx];
				break;
			}
		}

		if (!found_line)
		{
			throw std::invalid_argument("Line not found: " + line_name);
		}

		try
		{
			found_line->getTableOfStations().findElement(station_name);
		}
		catch (const std::invalid_argument&e)
		{
			std::cout << "STation not found in line!" << std::endl;
			return;
		}

		found_line->getTableOfStations().deleteElement(station_name);
	}
}
