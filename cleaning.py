import pandas as pd

#For cleaning airports.dat

airport_cols = [
    'AirportID', 'Name', 'City', 'Country', 'IATA', 'ICAO',
    'Latitude', 'Longitude', 'Altitude', 'Timezone', 'DST',
    'TzDB', 'Type', 'Source'
]

airports = pd.read_csv('airports.dat', header=None, names=airport_cols, na_values='\\N')

airports_clean = airports[
    (airports['IATA'].notna()) &           
    (airports['Type'] == 'airport')       
]


airports_clean = airports_clean[['IATA', 'Name', 'City', 'Country', 'Latitude', 'Longitude']]


airports_clean.to_csv('clean_airports.csv', index=False)

#For cleaning countries.dat

country_cols = ['CountryName', 'ISO2Code', 'AltCode']

countries = pd.read_csv('countries.dat', header=None, names=country_cols, quotechar='"', na_values='\\N')

countries_clean = countries[countries['ISO2Code'].notna()]

countries_clean = countries_clean[['CountryName', 'ISO2Code']]

countries_clean.to_csv('clean_countries.csv', index=False)

#For cleaning planes.dat

plane_cols = ['Model', 'IATA', 'ICAO']

planes = pd.read_csv('planes.dat', header=None, names=plane_cols, quotechar='"', na_values='\\N')

planes_clean = planes[(planes['IATA'].notna()) | (planes['ICAO'].notna())]

planes_clean = planes_clean[['Model', 'IATA', 'ICAO']]

planes_clean.to_csv('clean_planes.csv', index=False)

#For cleaning routes.dat

route_cols = [
    'Airline', 'AirlineID', 'SourceAirport', 'SourceAirportID',
    'DestinationAirport', 'DestinationAirportID', 'Codeshare', 'Stops', 'Equipment'
]

routes = pd.read_csv('routes.dat', header=None, names=route_cols, na_values='\\N')

routes_clean = routes[routes['Stops'] == 0]

routes_clean = routes_clean[
    routes_clean['SourceAirport'].notna() & 
    routes_clean['DestinationAirport'].notna()
]

routes_clean = routes_clean[routes_clean['Codeshare'] != 'Y']

routes_clean = routes_clean[['Airline', 'SourceAirport', 'DestinationAirport']]

routes_clean = routes_clean.drop_duplicates()

routes_clean.reset_index(drop=True, inplace=True)

routes_clean.to_csv('clean_routes.csv', index=False)


