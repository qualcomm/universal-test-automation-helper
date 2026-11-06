/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <string>
#include <type_traits>

namespace qualcomm::automation_core_library
{
    /**
     * Base class for CSV-style report writers. Derived classes implement WriteHeader()
     * to define their column layout.
     */
    class ReportWriter
    {
    private:
        /**
         * Writes the CSV column header row. Overridden by each concrete report type
         * (automation/test/performance) to declare its own set of columns.
         */
        virtual void WriteHeader() const;

    protected:
        /**
         * Absolute filesystem path of the report file being written.
         */
        std::string output_path_;

        /**
         * Field separator used when writing CSV rows (e.g. "," or ";").
         */
        std::string separator_;

        /**
         * Locale/culture name used to format numeric and date values.
         */
        std::string culture_name_;

        /**
         * Appends a single line to _OutputPath, creating the file and any missing parent
         * directories on first use.
         * @param line    Text to append, including any trailing newline the caller wants.
         */
        void WriteLine(const std::string& line) const;

        /**
         * Constructor for ReportWriter.
         * @param output_path    Absolute filesystem path where the report file will be written.
         */
        explicit ReportWriter(const std::string& output_path);

    public:
        virtual ~ReportWriter() = default;

        /**
         * Creates a report writer of type T, writes the Excel "sep=" hint line, then the
         * column header, so the resulting file opens correctly as CSV in spreadsheet apps.
         * @tparam T             Concrete writer type. Must derive from ReportWriter.
         * @param output_path    Absolute filesystem path where the report file will be written.
         * @return Fully constructed writer of type T, with header already written.
         */
        template <typename T>
        static T CreateWriter(const std::string& output_path)
        {
            static_assert(std::is_base_of<ReportWriter, T>::value, "Error: trying to create a non ReportWriter");
            T writer(output_path);
            const ReportWriter& base_writer = writer;
            base_writer.WriteLine("\"sep=" + base_writer.separator_ + "\"\n");
            base_writer.WriteHeader();
            return writer;
        }
    };
}