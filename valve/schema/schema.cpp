
bool c_schema_system::init()
{
	std::uintptr_t schema_interface_address = sdk->schema_system.address;

	std::uintptr_t schema_system_scope_array_ptr = 0U;
	if (!memory->read_raw(schema_interface_address + CS_OFFSETOF(CSchemaSystem, m_pScopeArray), &schema_system_scope_array_ptr, sizeof(std::uintptr_t)))
	{
		log_dbg("failed to read scope array ptr");
		return false;
	}

	int scope_size = memory->read<int>(schema_interface_address + CS_OFFSETOF(CSchemaSystem, m_nScopeSize));
	void** scope_array = new void* [scope_size];

	if (!memory->read_raw(schema_system_scope_array_ptr, scope_array, (scope_size * sizeof(void*))))
	{
		log_dbg("failed to read scope array");
		return false;
	}

	for (int i = 0; i <= scope_size; ++i)
	{
		CSchemaSystemTypeScope schema_scope{};
		if (!memory->read_raw(scope_array[i], &schema_scope, sizeof(CSchemaSystemTypeScope)) || !schema_scope.m_pDeclaredClasses)
			continue;

		CSchemaDeclaredClassEntry* declared_class_entries = new CSchemaDeclaredClassEntry[schema_scope.m_uNumDeclaredClasses + 1U];
		if (!memory->read_raw(schema_scope.m_pDeclaredClasses, declared_class_entries, (schema_scope.m_uNumDeclaredClasses + 1U) * sizeof(CSchemaDeclaredClassEntry)))
			continue;

		if (strcmp(schema_scope.m_szName, X("client.dll")) == 0)
		{
			for (std::uint16_t j = 0U; j < schema_scope.m_uNumDeclaredClasses; ++j)
			{
				CSchemaDeclaredClass declared_class{};
				if (!memory->read_raw(declared_class_entries[j].m_pDeclaredClass, &declared_class, sizeof(CSchemaDeclaredClass)))
					continue;

				SchemaClassInfoData_t schema_class{};
				if (!memory->read_raw(declared_class.m_pClassInfoData, &schema_class, sizeof(SchemaClassInfoData_t)))
					continue;

				char class_name[128]{};
				if (!memory->read_raw((void*)declared_class.m_szName, class_name, sizeof(class_name)))
					continue;

				std::uintptr_t class_fields_ptr = reinterpret_cast<std::uintptr_t>(schema_class.m_pFields);
				if (class_fields_ptr)
				{
					for (std::int16_t k = 0; k < schema_class.m_nFieldCount; ++k)
					{
						CSchemaField schema_field = memory->read<CSchemaField>(class_fields_ptr + (sizeof(CSchemaField) * k));
						if (!schema_field.m_pType)
							continue;

						char field_name[128]{};
						if (!memory->read_raw((void*)schema_field.m_szName, field_name, sizeof(field_name)))
							continue;

						const std::string schema_field_name = std::vformat(X("{}->{}"), std::make_format_args(class_name, field_name));
						map_offsets[FNV1A::Hash(schema_field_name.c_str())] = schema_field.m_uOffset;
					}
				}
			}
		}
	}

	delete[] scope_array;

	if (map_offsets.empty())
	{
		MessageBoxA(NULL, "offset capture failed - wait for cheat update", "error", MB_OK | MB_ICONERROR);
		ExitProcess(EXIT_FAILURE);
		return false;
	}

	log_dbg("captured %zu schema offsets", map_offsets.size());
	return true;
}
